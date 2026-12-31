"""Checks that a firmware image is marked for the expected board.

    python tools/check_board_marker.py .pio/build/esp32dev/firmware.bin grilleye

Devices refuse an image marked for another board (lib/BoardMarker). This catches a build where the
linker dropped or moved the marker, which a device would take for an older, unmarked release.
"""
import sys

# The same numbers as in lib/BoardMarker/BoardMarker.h
MAGIC = b"GRLYBRD1"
LAYOUT_VERSION = 1
OFFSET = 288
HEAD_BYTES = 312


def read_board(data):
    """The board an app image is marked for, None without a readable marker."""
    if len(data) < HEAD_BYTES or data[0] != 0xE9:
        return None
    marker = data[OFFSET:HEAD_BYTES]
    name = marker[9:]
    if marker[:8] != MAGIC or marker[8] != LAYOUT_VERSION or b"\0" not in name:
        return None
    return name.split(b"\0", 1)[0].decode("ascii", "replace")


def main(arguments):
    if len(arguments) != 2:
        print("Usage: check_board_marker.py IMAGE BOARD", file=sys.stderr)
        return 1
    path, expected = arguments
    with open(path, "rb") as image:
        board = read_board(image.read(HEAD_BYTES))
    if board != expected:
        found = "has no board marker" if board is None else f"is marked for '{board}'"
        print(f"{path} {found}, expected '{expected}'", file=sys.stderr)
        return 1
    print(f"{path} is marked for '{board}'")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
