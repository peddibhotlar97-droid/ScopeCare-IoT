"""Message rules for ScopeCare. PROPOSED: agree with Rahul before relying on them."""

STATES = ("IN_USE", "COOLING", "READY_TO_COVER", "REMINDER", "STORED", "FAULT")
DELAY_MIN_S, DELAY_MAX_S, DELAY_DEFAULT_S = 30, 3600, 180

# States that claim the microscope has cooled down.
COOLED_STATES = ("READY_TO_COVER", "REMINDER", "STORED")


def _is_number(value):
    return isinstance(value, (int, float)) and not isinstance(value, bool)


def parse_delay(value):
    """Return a valid reminder delay in whole seconds, or raise ValueError."""
    if not isinstance(value, int) or isinstance(value, bool):
        raise ValueError("Delay must be a whole number of seconds.")
    if not DELAY_MIN_S <= value <= DELAY_MAX_S:
        raise ValueError(f"Delay must be between {DELAY_MIN_S} and {DELAY_MAX_S} seconds.")
    return value


def parse_reading(payload):
    """Check a decoded uplink field by field.

    A bad or missing field becomes None (shown as "unknown") and is listed in
    "problems". Raises ValueError only if the payload is not an object.
    """
    if not isinstance(payload, dict):
        raise ValueError("Payload is not a JSON object.")
    problems = []

    def take(name, ok):
        value = payload.get(name)
        if name not in payload:
            problems.append(f"missing {name}")
            return None
        if not ok(value):
            problems.append(f"invalid {name}")
            return None
        return value

    is_bool = lambda v: isinstance(v, bool)
    temperature_valid = take("temperature_valid", is_bool) is True
    cover_valid = take("cover_valid", is_bool) is True

    temperature = None
    if temperature_valid:
        # -55 to 125 C is the DS18B20 measuring range.
        temperature = take("temperature_c", lambda v: _is_number(v) and -55 <= v <= 125)
        temperature_valid = temperature is not None

    cover = take("cover_present", is_bool) if cover_valid else None
    state = take("state", lambda v: v in STATES)

    delay = take("reminder_delay_s",
                 lambda v: isinstance(v, int) and not isinstance(v, bool)
                 and DELAY_MIN_S <= v <= DELAY_MAX_S)

    # Invalid sensor data must never be shown as ready.
    if state in COOLED_STATES and not temperature_valid:
        problems.append(f"{state} reported without a valid temperature")
        state = "FAULT"
    elif state == "STORED" and cover is not True:
        problems.append("STORED reported without a confirmed cover")
        state = "FAULT"

    return {
        "temperature_c": temperature,
        "cover_present": cover,
        "state": state,
        "reminder_delay_s": delay,
        "problems": problems,
    }
