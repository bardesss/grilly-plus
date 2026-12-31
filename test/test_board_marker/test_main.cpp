#include <string.h>
#include <vector>
#include <unity.h>
#include "BoardMarker.h"

using namespace board_marker;

void setUp(){}
void tearDown(){}

// The first bytes of an app image, with a marker for the board. nullptr leaves the marker out, like
// every release before the marker existed.
static std::vector<uint8_t> image(const char* board){
    std::vector<uint8_t> head(HEAD_BYTES, 0);
    head[0] = 0xE9;
    if(board != nullptr){
        Marker marker = {};
        memcpy(marker.magic, MAGIC, sizeof(MAGIC));
        marker.layout = LAYOUT_VERSION;
        strncpy(marker.board, board, sizeof(marker.board) - 1);
        memcpy(head.data() + OFFSET, &marker, sizeof(marker));
    }
    return head;
}

static void expect(Verdict verdict, const std::vector<uint8_t>& head, size_t length, const char* running, bool allow_unmarked){
    TEST_ASSERT_EQUAL_INT((int)verdict, (int)check(head.data(), length, running, allow_unmarked));
}

void test_the_place_in_the_image_is_fixed(){
    // Part of the image format: tools/check_board_marker.py uses the same numbers
    TEST_ASSERT_EQUAL_UINT32(288, OFFSET);
    TEST_ASSERT_EQUAL_UINT32(312, HEAD_BYTES);
}

void test_a_grilleye_takes_its_own_and_unmarked_images(){
    expect(Verdict::ACCEPT,      image("grilleye"), 312, "grilleye", true);
    expect(Verdict::ACCEPT,      image(nullptr),    312, "grilleye", true);     // going back to an older release
    expect(Verdict::WRONG_BOARD, image("diy"),      312, "grilleye", true);
}

void test_a_diy_unit_only_takes_its_own_images(){
    expect(Verdict::ACCEPT,      image("diy"),      312, "diy", false);
    expect(Verdict::WRONG_BOARD, image("grilleye"), 312, "diy", false);
    expect(Verdict::NO_MARKER,   image(nullptr),    312, "diy", false);
}

void test_waits_until_the_marker_is_complete(){
    expect(Verdict::NEED_MORE, image("diy"), 0,   "diy", false);
    expect(Verdict::NEED_MORE, image("diy"), 1,   "diy", false);
    expect(Verdict::NEED_MORE, image("diy"), 311, "diy", false);
    expect(Verdict::NEED_MORE, image("diy"), 311, "grilleye", true);
}

void test_refuses_other_files_at_the_first_byte(){
    std::vector<uint8_t> full_image(HEAD_BYTES, 0xFF);     // a -full.bin starts with padding
    expect(Verdict::NOT_FIRMWARE, full_image, 1,   "grilleye", true);
    expect(Verdict::NOT_FIRMWARE, full_image, 312, "diy", false);
}

void test_a_damaged_magic_is_no_marker(){
    std::vector<uint8_t> head = image("grilleye");
    head[OFFSET + 3] ^= 0xFF;
    expect(Verdict::ACCEPT,    head, 312, "grilleye", true);
    expect(Verdict::NO_MARKER, head, 312, "diy", false);
}

void test_refuses_an_unknown_layout(){
    std::vector<uint8_t> head = image("grilleye");
    head[OFFSET + 8] = 2;
    expect(Verdict::WRONG_BOARD, head, 312, "grilleye", true);
}

void test_compares_the_whole_board_name(){
    expect(Verdict::WRONG_BOARD, image("grilleye2"), 312, "grilleye", true);
    expect(Verdict::WRONG_BOARD, image("grill"),     312, "grilleye", true);

    std::vector<uint8_t> unterminated = image("grilleye");
    memset(unterminated.data() + OFFSET + 9, 'a', 15);
    expect(Verdict::WRONG_BOARD, unterminated, 312, "grilleye", true);
    expect(Verdict::WRONG_BOARD, unterminated, 312, "aaaaaaaaaaaaaaa", true);   // 15 long, but not terminated
}

int main(){
    UNITY_BEGIN();
    RUN_TEST(test_the_place_in_the_image_is_fixed);
    RUN_TEST(test_a_grilleye_takes_its_own_and_unmarked_images);
    RUN_TEST(test_a_diy_unit_only_takes_its_own_images);
    RUN_TEST(test_waits_until_the_marker_is_complete);
    RUN_TEST(test_refuses_other_files_at_the_first_byte);
    RUN_TEST(test_a_damaged_magic_is_no_marker);
    RUN_TEST(test_refuses_an_unknown_layout);
    RUN_TEST(test_compares_the_whole_board_name);
    return UNITY_END();
}
