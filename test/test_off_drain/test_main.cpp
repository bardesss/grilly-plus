#include <unity.h>
#include "OffDrain.h"

using namespace off_drain;

static Record record;

void setUp(){ record = Record(); }
void tearDown(){}

static Reading reading(int percentage, int capacity_mah){
    Reading r;
    r.ok           = true;
    r.percentage   = percentage;
    r.millivolts   = 3500;
    r.current_ma   = -3;
    r.capacity_mah = capacity_mah;
    return r;
}

void test_no_record_gives_no_report(){
    TEST_ASSERT_FALSE(started(record, 1000, reading(50, 2000)).valid);
}

void test_two_weeks_from_65_to_10_percent(){
    switched_off(record, 1000, 65, 3900);
    Report r = started(record, 1000 + 14 * 86400, reading(10, 2000));
    TEST_ASSERT_TRUE(r.valid);
    TEST_ASSERT_EQUAL_UINT32(14 * 86400, r.off_s);
    TEST_ASSERT_EQUAL_INT(65, r.off_percentage);
    TEST_ASSERT_EQUAL_INT(3900, r.off_millivolts);
    TEST_ASSERT_EQUAL_INT(-3, r.wake.current_ma);
    TEST_ASSERT_EQUAL_INT32(3273, r.average_ua);   // 1100 mAh in 336 hours
}

void test_false_wakes_add_up(){
    switched_off(record, 1000, 65, 3900);
    false_wake(record, 1100, 200);
    false_wake(record, 1200, 350);
    Report r = started(record, 2000, reading(65, 2000));
    TEST_ASSERT_EQUAL_UINT32(2, r.false_wakes);
    TEST_ASSERT_EQUAL_UINT32(550, r.awake_ms);
    TEST_ASSERT_EQUAL_UINT32(1000, r.off_s);
    TEST_ASSERT_EQUAL_INT32(0, r.average_ua);
}

void test_switching_off_again_starts_over(){
    switched_off(record, 1000, 65, 3900);
    false_wake(record, 1100, 200);
    switched_off(record, 5000, 40, 3700);
    Report r = started(record, 5010, reading(40, 2000));
    TEST_ASSERT_EQUAL_UINT32(0, r.false_wakes);
    TEST_ASSERT_EQUAL_UINT32(0, r.awake_ms);
    TEST_ASSERT_EQUAL_UINT32(10, r.off_s);
}

void test_false_wake_without_a_record_counts_from_there(){
    false_wake(record, 700, 200);
    Report r = started(record, 800, reading(40, 2000));
    TEST_ASSERT_TRUE(r.valid);
    TEST_ASSERT_EQUAL_UINT32(1, r.false_wakes);
    TEST_ASSERT_EQUAL_INT(-1, r.off_percentage);
    TEST_ASSERT_EQUAL_INT32(-1, r.average_ua);
}

void test_no_average_when_it_cannot_be_known(){
    switched_off(record, 1000, 40, 3700);
    TEST_ASSERT_EQUAL_INT32(-1, started(record, 5000, reading(80, 2000)).average_ua);   // charged while off
    TEST_ASSERT_EQUAL_INT32(-1, started(record, 5000, reading(30, 0)).average_ua);      // no capacity
    TEST_ASSERT_EQUAL_INT32(-1, started(record, 5000, Reading()).average_ua);           // gauge didn't answer
    TEST_ASSERT_EQUAL_INT32(-1, started(record, 1000, reading(30, 2000)).average_ua);   // no time passed
}

int main(int argc, char** argv){
    UNITY_BEGIN();
    RUN_TEST(test_no_record_gives_no_report);
    RUN_TEST(test_two_weeks_from_65_to_10_percent);
    RUN_TEST(test_false_wakes_add_up);
    RUN_TEST(test_switching_off_again_starts_over);
    RUN_TEST(test_false_wake_without_a_record_counts_from_there);
    RUN_TEST(test_no_average_when_it_cannot_be_known);
    return UNITY_END();
}
