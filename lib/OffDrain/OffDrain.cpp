#include "OffDrain.h"

namespace off_drain {

void switched_off(Record& record, uint32_t now_s, int percentage, int millivolts){
    record.magic       = MAGIC;
    record.off_at_s    = now_s;
    record.false_wakes = 0;
    record.awake_ms    = 0;
    record.percentage  = (int16_t)percentage;
    record.millivolts  = (uint16_t)millivolts;
}

void false_wake(Record& record, uint32_t now_s, uint32_t awake_ms){
    if(record.magic != MAGIC){ switched_off(record, now_s, -1, 0); }
    record.false_wakes++;
    record.awake_ms += awake_ms;
}

Report started(const Record& record, uint32_t now_s, const Reading& wake){
    Report report;
    if(record.magic != MAGIC){ return report; }

    report.valid          = true;
    report.off_s          = now_s > record.off_at_s ? now_s - record.off_at_s : 0;
    report.false_wakes    = record.false_wakes;
    report.awake_ms       = record.awake_ms;
    report.off_percentage = record.percentage;
    report.off_millivolts = record.millivolts;
    report.wake           = wake;

    // A charge while off makes the percentage go up, then there is no drain to work out
    if(wake.ok && wake.capacity_mah > 0 && report.off_s > 0
       && record.percentage >= 0 && record.percentage >= wake.percentage){
        // percent / 100 * mAh * 1000 µA/mA * 3600 s/h / s
        int64_t used = (int64_t)(record.percentage - wake.percentage) * wake.capacity_mah * 36000;
        report.average_ua = (int32_t)(used / report.off_s);
    }
    return report;
}

}
