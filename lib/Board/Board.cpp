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

}
