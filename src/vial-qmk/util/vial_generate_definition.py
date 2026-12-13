#!/usr/bin/env python3
import sys
import json
import lzma

def main():
    if len(sys.argv) not in (3, 4):
        print("Usage: vial_generate_definition.py path-to-vial.json path-to-output.h [keycode-overlay.json]")
        return 1

    with open(sys.argv[1], "r") as inf:
        definition = json.load(inf)

    if len(sys.argv) == 4:
        keys = definition["customKeycodes"]
        with open(sys.argv[3]) as overlay:
            for slot, entry in json.load(overlay).items():
                index = int(slot)
                if not 0 <= index < len(keys) or keys[index]["name"] != f"RESERVED_{index:02d}":
                    raise ValueError(f"Custom keycode slot {slot} is not reserved")
                keys[index] = entry

    # minify json
    data = json.dumps(definition, separators=(',', ':')).strip()

    # compress
    data = lzma.compress(data.encode("utf-8"))

    with open(sys.argv[2], "w") as outf:
        outf.write("#pragma once\n")
        outf.write("static const unsigned char keyboard_definition[] PROGMEM = {")
        arr = ["0x{:02X}".format(b) for b in data]
        outf.write(", ".join(arr))
        outf.write("};\n")

    return 0

if __name__ == "__main__":
    sys.exit(main())
