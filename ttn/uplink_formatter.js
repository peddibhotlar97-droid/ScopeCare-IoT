// TTN uplink formatter, fPort 1. Matches firmware/cover-radio/src/payload.cpp
function decodeUplink(input) {
  var b = input.bytes;
  var states = ["IN_USE", "COOLING", "READY_TO_COVER", "REMINDER", "STORED", "FAULT"];
  var temp = (b[1] << 8) | b[2];
  if (temp > 32767) temp -= 65536;
  return { data: {
    temperature_c: (b[3] & 1) ? temp / 100 : null,
    temperature_valid: !!(b[3] & 1),
    cover_present: !!(b[3] & 2),
    cover_valid: !!(b[3] & 4),
    state: states[b[0]] || "FAULT",
    reminder_delay_s: (b[4] << 8) | b[5]
  }};
}
