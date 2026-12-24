#!/usr/bin/env python3
import argparse
import json
import urllib.parse
import urllib.request
from pathlib import Path


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("endpoint")
    parser.add_argument("output", type=Path)
    parser.add_argument("params", nargs="*")
    parser.add_argument("--program", default="/7days_a320.bin")
    args = parser.parse_args()
    params = dict(item.split("=", 1) for item in args.params)
    params["program"] = args.program
    url = "http://127.0.0.1:8089/" + args.endpoint + "?" + urllib.parse.urlencode(params)
    opener = urllib.request.build_opener(urllib.request.ProxyHandler({}))
    with opener.open(url, timeout=120) as response:
        data = response.read()
    json.loads(data)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_bytes(data + (b"" if data.endswith(b"\n") else b"\n"))
    print(f"{args.output}: {len(data)} bytes")


if __name__ == "__main__":
    main()
