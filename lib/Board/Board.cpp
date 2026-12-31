#include "Board.h"
#include "BoardMarker.h"

namespace board {

// The linker script puts this section right behind the app description, at board_marker::OFFSET in
// the image. id() uses it, so the linker can't drop it. tools/check_board_marker.py checks both.
extern const board_marker::Marker MARKER;
__attribute__((used, section(".rodata_custom_desc")))
const board_marker::Marker MARKER = {
    {'G','R','L','Y','B','R','D','1'},      // board_marker::MAGIC
    board_marker::LAYOUT_VERSION,
    "grilleye",
};

const char* id(){
    return MARKER.board;
}

const char* refuse_update(const uint8_t* head, size_t length){
    switch(board_marker::check(head, length, id(), ALLOW_UNMARKED)){
        case board_marker::Verdict::ACCEPT:       return nullptr;
        case board_marker::Verdict::NEED_MORE:    // the whole file is shorter than an image's header
        case board_marker::Verdict::NOT_FIRMWARE: return NOT_FIRMWARE_ERROR;
        case board_marker::Verdict::WRONG_BOARD:
        case board_marker::Verdict::NO_MARKER:    return WRONG_BOARD_ERROR;
    }
    return WRONG_BOARD_ERROR;
}

}
