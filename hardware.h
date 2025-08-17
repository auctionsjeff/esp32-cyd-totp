#ifndef HARDWARE_H
#define HARDWARE_H

void setup_display();
void setup_touch();
void setup_rtc();
time_t get_rtc_time();
void set_rtc_time(time_t timestamp);
void sync_system_time_with_rtc();

#endif
