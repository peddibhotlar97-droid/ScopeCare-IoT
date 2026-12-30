"""ScopeCare dashboard. Run:  python app.py  (simulator)  or  python app.py --ttn"""
import argparse

from flask import Flask, jsonify, request

from schema import DELAY_MAX_S, DELAY_MIN_S
from sources import Simulator, TtnMqtt
from store import Store


def create_app(store, source, mode):
    app = Flask(__name__)
    app.config["TRUSTED_HOSTS"] = ["127.0.0.1", "localhost"]

    @app.get("/")
    def index():
        return app.send_static_file("index.html")

    @app.get("/api/status")
    def status():
        return jsonify(mode=mode, delay_min_s=DELAY_MIN_S, delay_max_s=DELAY_MAX_S,
                       **store.snapshot())

    @app.post("/api/delay")
    def set_delay():
        body = request.get_json(silent=True)
        if not isinstance(body, dict):
            return jsonify(error="Send a JSON object."), 400
        try:
            store.request_delay(body.get("seconds"), source.send_delay)
        except ValueError as error:
            return jsonify(error=str(error)), 400
        except ConnectionError as error:
            return jsonify(error=str(error)), 503
        return jsonify(ok=True), 202

    return app


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--ttn", action="store_true", help="use The Things Network")
    parser.add_argument("--port", type=int, default=5000)
    parser.add_argument("--stale-after", type=int,
                        help="seconds without data before it counts as stale")
    args = parser.parse_args()

    store = Store(args.stale_after or (900 if args.ttn else 15))
    source = TtnMqtt(store) if args.ttn else Simulator(store)
    source.start()
    create_app(store, source, "ttn" if args.ttn else "simulator").run(
        host="127.0.0.1", port=args.port)


if __name__ == "__main__":
    main()
