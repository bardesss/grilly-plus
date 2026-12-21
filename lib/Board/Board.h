#pragma once

// The board this firmware is built for, chosen with a build flag in platformio.ini
#ifndef BOARD_GRILLEYE
    #error "Choose a board in platformio.ini: -D BOARD_GRILLEYE"
#endif

namespace board {

// The name in this image's board marker, see lib/BoardMarker
const char* id();

// Releases from before the marker existed are all for the Grilleye, so going back to one is fine
constexpr bool ALLOW_UNMARKED      = true;

// How the name of this board's update file in a GitHub release ends
constexpr char UPDATE_SUFFIX[]     = "-ota.bin";

constexpr char WRONG_BOARD_ERROR[] = "This firmware is for another device. Use the -ota.bin file.";

}
