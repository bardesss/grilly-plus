#pragma once
#include <stdint.h>

// Finds out where the battery goes while the grill is off. "Off" is deep sleep, so a record in RTC
// memory survives it: what the battery read at switch-off, and how often the chip woke up without
// the button being held long enough to start. Plain C++ without Arduino, so test/test_off_drain
// runs on the host: pio test -e native
namespace off_drain {

    constexpr uint32_t MAGIC = 0x0FFD8A17;

    // One reading of the fuel gauge. ok is false when it didn't answer, the rest is 0 then.
    struct Reading {
        bool     ok           = false;
        int16_t  percentage   = 0;
        uint16_t millivolts   = 0;
        int16_t  current_ma   = 0;   // average current, negative = discharging
        uint16_t capacity_mah = 0;   // full charge capacity as the gauge has it
    };

    // Lives in RTC memory, which is only zeroed at power-on. No initialisers, so that it stays plain data.
    struct Record {
        uint32_t magic;
        uint32_t off_at_s;        // clock at switch-off, it runs on through deep sleep
        uint32_t false_wakes;     // wakes that went straight back to sleep
        uint32_t awake_ms;        // time spent in those wakes, without the boot loader
        int16_t  percentage;      // at switch-off, -1 = unknown
        uint16_t millivolts;      // at switch-off, 0 = unknown
    };

    // What the start after an off period found, for the api
    struct Report {
        bool     valid       = false;   // false when this start didn't come out of deep sleep
        uint32_t off_s       = 0;
        uint32_t false_wakes = 0;
        uint32_t awake_ms    = 0;
        int16_t  off_percentage = -1;
        uint16_t off_millivolts = 0;
        Reading  wake;
        int32_t  average_ua  = -1;      // average drain while off, -1 = can't be worked out
    };

    // The grill is switched off now
    void switched_off(Record& record, uint32_t now_s, int percentage, int millivolts);

    // The grill woke up but goes back to sleep. Starts a record when there is none.
    void false_wake(Record& record, uint32_t now_s, uint32_t awake_ms);

    // The grill really starts, out of deep sleep
    Report started(const Record& record, uint32_t now_s, const Reading& wake);
}
