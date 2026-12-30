import json
import pathlib
import sys
from types import SimpleNamespace

import pytest

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "dashboard"))

from app import create_app
from schema import STATES, parse_reading
from sources import SCRIPT, Simulator, TtnMqtt
from store import Store

SAMPLES = ROOT / "docs" / "sample-data"
GOOD = json.loads((SAMPLES / "uplink-ready.json").read_text())


class Clock:
    now = 1000.0

    def __call__(self):
        return self.now


def make():
    clock = Clock()
    store = Store(stale_after_s=60, clock=clock)
    store.set_connected(True)
    sim = Simulator(store)
    client = create_app(store, sim, "simulator").test_client()
    return clock, store, sim, client


def test_sample_messages_parse_cleanly():
    for name in ("uplink-ready.json", "uplink-probe-fault.json"):
        assert parse_reading(json.loads((SAMPLES / name).read_text()))["problems"] == []


def test_simulator_covers_every_state_without_problems():
    _, store, sim, _ = make()
    seen = set()
    for _ in SCRIPT:
        sim.step()
        reading = store.snapshot()["reading"]
        assert reading["problems"] == []
        seen.add(reading["state"])
    assert seen == set(STATES)


@pytest.mark.parametrize("field", GOOD)
def test_missing_field_is_reported(field):
    reading = parse_reading({k: v for k, v in GOOD.items() if k != field})
    assert f"missing {field}" in reading["problems"]


@pytest.mark.parametrize("change", [
    {"temperature_valid": False},
    {"temperature_c": None},
    {"temperature_c": "27"},
    {"temperature_c": 900},
    {"temperature_c": float("nan")},
])
def test_bad_temperature_is_never_ready(change):
    assert parse_reading(GOOD | change)["state"] == "FAULT"


def test_stored_needs_a_confirmed_cover():
    assert parse_reading(GOOD | {"state": "STORED"})["state"] == "FAULT"


def test_non_object_is_rejected_and_keeps_last_reading():
    _, store, _, _ = make()
    store.ingest(GOOD)
    assert store.ingest(["nonsense"]) is False
    snapshot = store.snapshot()
    assert snapshot["reading"]["state"] == "READY_TO_COVER"
    assert snapshot["last_error"]


def test_data_goes_stale():
    clock, store, _, _ = make()
    assert store.snapshot()["stale"]
    store.ingest(GOOD)
    assert not store.snapshot()["stale"]
    clock.now += 61
    assert store.snapshot()["stale"]


@pytest.mark.parametrize("value", [None, "200", 12.5, True, 29, 3601])
def test_invalid_delay_is_not_sent(value):
    _, store, sim, client = make()
    assert client.post("/api/delay", json={"seconds": value}).status_code == 400
    assert sim.pending is None
    assert store.snapshot()["request_status"] == "none"


def test_non_json_request_is_refused():
    _, _, _, client = make()
    assert client.post("/api/delay", data="seconds=200").status_code == 400


def test_delay_is_refused_when_disconnected():
    _, store, sim, client = make()
    store.set_connected(False)
    assert client.post("/api/delay", json={"seconds": 200}).status_code == 503
    assert sim.pending is None


def test_delay_is_pending_until_device_confirms():
    _, store, sim, client = make()
    sim.step()
    assert client.post("/api/delay", json={"seconds": 200}).status_code == 202
    assert store.snapshot()["request_status"] == "pending"
    sim.step()  # uplink sent before the device picked up the setting
    assert store.snapshot()["confirmed_delay_s"] == 180
    sim.step()
    assert store.snapshot()["confirmed_delay_s"] == 200
    assert store.snapshot()["request_status"] == "confirmed"


def test_ttn_topics_uplink_and_downlink():
    store = Store(stale_after_s=60)
    ttn = TtnMqtt(store, env={"TTN_APP_ID": "app", "TTN_API_KEY": "test-key", "TTN_DEVICE_ID": "dev"})
    assert ttn.up_topic == "v3/app@ttn/devices/dev/up"

    body = json.dumps({"uplink_message": {"decoded_payload": GOOD}}).encode()
    ttn.on_message(None, None, SimpleNamespace(payload=body))
    assert store.snapshot()["reading"]["state"] == "READY_TO_COVER"

    ttn.on_message(None, None, SimpleNamespace(payload=b"not json"))
    assert store.snapshot()["last_error"]

    sent = []
    ttn.client.publish = lambda topic, data, qos: sent.append((topic, data)) or SimpleNamespace(rc=0)
    ttn.send_delay(240)
    assert sent[0][0] == "v3/app@ttn/devices/dev/down/replace"
    assert json.loads(sent[0][1])["downlinks"][0]["decoded_payload"] == {"set_reminder_delay_s": 240}


def test_ttn_needs_credentials():
    with pytest.raises(SystemExit):
        TtnMqtt(Store(stale_after_s=60), env={})
