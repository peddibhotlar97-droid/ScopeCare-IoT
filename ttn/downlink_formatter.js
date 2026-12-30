// TTN downlink formatter, fPort 1. Input: { set_reminder_delay_s: 240 }
function encodeDownlink(input) {
  var delay = input.data.set_reminder_delay_s;
  if (delay < 30 || delay > 3600) return { errors: ["delay must be 30-3600 s"] };
  return { bytes: [0x01, delay >> 8, delay & 0xFF], fPort: 1 };
}
