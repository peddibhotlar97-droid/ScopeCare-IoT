"""Latest device data, shared between the data source and the web server."""
import threading
import time

from schema import parse_delay, parse_reading


class Store:
    def __init__(self, stale_after_s, clock=time.time):
        self._lock = threading.Lock()
        self._clock = clock
        self.stale_after_s = stale_after_s
        self.connected = False
        self._reading = None
        self._last_contact = None
        self._requested = None
        self._confirmed = None
        self._error = None

    def set_connected(self, connected):
        with self._lock:
            self.connected = connected

    def ingest(self, payload):
        """Accept one decoded uplink. Returns False if it was rejected."""
        try:
            reading = parse_reading(payload)
        except ValueError as error:
            self.reject(str(error))
            return False
        with self._lock:
            self._reading = reading
            self._last_contact = self._clock()
            self._error = None
            if reading["reminder_delay_s"] is not None:
                self._confirmed = reading["reminder_delay_s"]
        return True

    def reject(self, reason):
        with self._lock:
            self._error = reason

    def request_delay(self, value, send):
        """Validate a new delay and pass it to send(). It stays "pending" until
        the device reports the same value back."""
        delay = parse_delay(value)
        if not self.connected:
            raise ConnectionError("Not connected, so the setting was not sent.")
        send(delay)
        with self._lock:
            self._requested = delay

    def snapshot(self):
        with self._lock:
            age = None if self._last_contact is None else self._clock() - self._last_contact
            if self._requested is None:
                status = "none"
            else:
                status = "confirmed" if self._requested == self._confirmed else "pending"
            return {
                "connected": self.connected,
                "reading": self._reading,
                "last_contact": self._last_contact,
                "age_s": age,
                "stale": age is None or age > self.stale_after_s,
                "requested_delay_s": self._requested,
                "confirmed_delay_s": self._confirmed,
                "request_status": status,
                "last_error": self._error,
            }
