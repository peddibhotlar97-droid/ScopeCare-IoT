# ScopeCare dashboard

## Run with simulated data (no hardware or broker needed)
    python3 -m venv .venv
    source .venv/bin/activate
    pip install -r requirements.txt
    python app.py --port 5050

Open http://127.0.0.1:5050. Tests: `python -m pytest tests`

## Run with The Things Network (not yet tested with a real account)
Set `TTN_APP_ID`, `TTN_API_KEY` and `TTN_DEVICE_ID` in your terminal, then
`python app.py --ttn --port 5050`. Optional: `TTN_TENANT` (ttn), `TTN_HOST`
(eu1.cloud.thethings.network), `TTN_F_PORT` (2). Never commit the key.

## Messages (proposed, needs agreement with Rahul)
Samples are in `../docs/sample-data/`.

| Field | Type | Meaning |
|---|---|---|
| `state` | text | IN_USE, COOLING, READY_TO_COVER, REMINDER, STORED, FAULT |
| `temperature_c` | number or null | degrees Celsius |
| `temperature_valid` | true/false | |
| `cover_present` | true/false | |
| `cover_valid` | true/false | |
| `reminder_delay_s` | whole number, 30 to 3600 | delay the device is using |

Downlink: `set_reminder_delay_s`. The dashboard shows it as waiting until the
device reports the same `reminder_delay_s`. "Last contact" is the time the
dashboard received the message, so the device needs no clock.

The radio bytes, TTN payload formatters (including `encodeDownlink`) and the
port number are Rahul's part.
