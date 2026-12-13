#!/usr/bin/env python3
import argparse
import sys
import json
import lzma

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("definition")
    parser.add_argument("output")
    parser.add_argument("overlay", nargs="?")
    parser.add_argument("--custom-keycodes-from")
    args = parser.parse_args()

    with open(args.definition) as inf:
        definition = json.load(inf)

    if args.custom_keycodes_from:
        with open(args.custom_keycodes_from) as source:
            definition["customKeycodes"] = json.load(source)["customKeycodes"]

    if args.overlay:
        keys = definition["customKeycodes"]
        with open(args.overlay) as overlay:
            for slot, entry in json.load(overlay).items():
                index = int(slot)
                if not 0 <= index < len(keys) or keys[index]["name"] != f"RESERVED_{index:02d}":
                    raise ValueError(f"Custom keycode slot {slot} is not reserved")
                keys[index] = entry

    # minify json
    data = json.dumps(definition, separators=(',', ':')).strip()

    # compress
    data = lzma.compress(data.encode("utf-8"))

    with open(args.output, "w") as outf:
        outf.write("#pragma once\n")
        outf.write("static const unsigned char keyboard_definition[] PROGMEM = {")
        arr = ["0x{:02X}".format(b) for b in data]
        outf.write(", ".join(arr))
        outf.write("};\n")

    return 0

if __name__ == "__main__":
    sys.exit(main())
