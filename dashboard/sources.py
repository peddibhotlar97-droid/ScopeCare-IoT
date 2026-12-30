"""Where data comes from: a built-in simulator, or TTN over MQTT."""
import json
import os
import threading
import time

from schema import DELAY_DEFAULT_S

# (state, temperature, temperature_valid, cover_present). Made-up demo values:
# they are NOT a cooling criterion for any real microscope.
SCRIPT = [
    ("IN_USE", 31.0, True, False),
    ("IN_USE", 44.5, True, False),
    ("COOLING", 39.0, True, False),
    ("COOLING", 32.5, True, False),
    ("READY_TO_COVER", 27.0, True, False),
    ("REMINDER", 25.5, True, False),
    ("STORED", 24.0, True, True),
    ("FAULT", None, False, True),
]


class Simulator:
    """Fake device. Like a LoRaWAN Class A node, it only picks up a new setting
    right after sending an uplink, so confirmation arrives one message later."""

    def __init__(self, store, interval_s=4):
        self.store = store
        self.interval_s = interval_s
        self.delay = DELAY_DEFAULT_S
        self.pending = None
        self.index = 0

    def step(self):
        state, temperature, valid, cover = SCRIPT[self.index % len(SCRIPT)]
        self.index += 1
        self.store.ingest({
            "state": state,
            "temperature_c": temperature,
            "temperature_valid": valid,
            "cover_present": cover,
            "cover_valid": True,
            "reminder_delay_s": self.delay,
        })
        if self.pending is not None:
            self.delay, self.pending = self.pending, None

    def send_delay(self, delay):
        self.pending = delay

    def start(self):
        self.store.set_connected(True)

        def run():
            while True:
                self.step()
                time.sleep(self.interval_s)

        threading.Thread(target=run, daemon=True).start()


class TtnMqtt:
    """The Things Network MQTT server. Not yet tested against a real account."""

    def __init__(self, store, env=os.environ):
        import paho.mqtt.client as mqtt

        missing = [k for k in ("TTN_APP_ID", "TTN_API_KEY", "TTN_DEVICE_ID") if not env.get(k)]
        if missing:
            raise SystemExit("Set these environment variables first: " + ", ".join(missing))

        self.store = store
        username = f"{env['TTN_APP_ID']}@{env.get('TTN_TENANT', 'ttn')}"
        base = f"v3/{username}/devices/{env['TTN_DEVICE_ID']}"
        self.up_topic = base + "/up"
        # "replace" keeps only the newest setting in the downlink queue.
        self.down_topic = base + "/down/replace"
        self.f_port = int(env.get("TTN_F_PORT", "2"))
        self.host = env.get("TTN_HOST", "eu1.cloud.thethings.network")

        self.client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2)
        self.client.username_pw_set(username, env["TTN_API_KEY"])
        self.client.tls_set()
        self.client.on_connect = self.on_connect
        self.client.on_disconnect = self.on_disconnect
        self.client.on_message = self.on_message

    def on_connect(self, client, userdata, flags, reason_code, properties):
        if reason_code.is_failure:
            self.store.set_connected(False)
            self.store.reject(f"MQTT login failed: {reason_code}")
            return
        client.subscribe(self.up_topic)
        self.store.set_connected(True)

    def on_disconnect(self, client, userdata, flags, reason_code, properties):
        self.store.set_connected(False)

    def on_message(self, client, userdata, message):
        try:
            payload = json.loads(message.payload)["uplink_message"]["decoded_payload"]
        except (ValueError, KeyError, TypeError):
            self.store.reject("Uplink without a decoded payload (check the TTN formatter).")
            return
        self.store.ingest(payload)

    def send_delay(self, delay):
        body = {"downlinks": [{
            "f_port": self.f_port,
            "decoded_payload": {"set_reminder_delay_s": delay},
            "priority": "NORMAL",
        }]}
        info = self.client.publish(self.down_topic, json.dumps(body), qos=1)
        if info.rc != 0:
            raise ConnectionError("The setting could not be sent.")

    def start(self):
        # connect_async + loop_start retries automatically after a network loss.
        self.client.connect_async(self.host, 8883)
        self.client.loop_start()
