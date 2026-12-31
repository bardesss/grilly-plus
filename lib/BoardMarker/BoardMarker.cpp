#include <string.h>
#include "BoardMarker.h"

namespace board_marker {

namespace {
    constexpr uint8_t APP_IMAGE_MAGIC = 0xE9;   // the first byte of every ESP32 app image
}

Verdict check(const uint8_t* head, size_t length, const char* running_board, bool allow_unmarked){
    if(length == 0){ return Verdict::NEED_MORE; }
    if(head[0] != APP_IMAGE_MAGIC){ return Verdict::NOT_FIRMWARE; }
    if(length < HEAD_BYTES){ return Verdict::NEED_MORE; }

    Marker marker;
    memcpy(&marker, head + OFFSET, sizeof(marker));
    if(memcmp(marker.magic, MAGIC, sizeof(MAGIC)) != 0){
        return allow_unmarked ? Verdict::ACCEPT : Verdict::NO_MARKER;
    }

    bool terminated = memchr(marker.board, '\0', sizeof(marker.board)) != nullptr;
    if(marker.layout != LAYOUT_VERSION || !terminated || strcmp(marker.board, running_board) != 0){
        return Verdict::WRONG_BOARD;
    }
    return Verdict::ACCEPT;
}

}
