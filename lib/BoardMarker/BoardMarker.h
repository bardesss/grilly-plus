#pragma once
#include <stddef.h>
#include <stdint.h>

// Tells which board a firmware image is made for, so a device can refuse an image for another board.
// Hardware-free, test/test_board_marker runs on the host: pio test -e native
namespace board_marker {

constexpr char    MAGIC[8]       = {'G','R','L','Y','B','R','D','1'};
// Don't raise this: devices refuse an unknown layout, so every device in use would refuse all newer
// releases, also those for its own board
constexpr uint8_t LAYOUT_VERSION = 1;

// Part of the image format, also read by tools/check_board_marker.py
struct Marker {
    char    magic[8];
    uint8_t layout;
    char    board[15];      // zero-terminated
};
static_assert(sizeof(Marker) == 24, "The marker is part of the image format");

// Right behind the image header (24), the first segment's header (8) and the app description (256)
constexpr size_t OFFSET     = 288;
constexpr size_t HEAD_BYTES = OFFSET + sizeof(Marker);

enum class Verdict {
    NEED_MORE,      // fewer than HEAD_BYTES so far
    ACCEPT,
    NOT_FIRMWARE,   // not an app image, for example a -full.bin
    WRONG_BOARD,    // made for another board, or a marker this version can't read
    NO_MARKER,      // from before the marker existed, and this board doesn't accept that
};

// head holds the first length bytes of the image
Verdict check(const uint8_t* head, size_t length, const char* running_board, bool allow_unmarked);

}
