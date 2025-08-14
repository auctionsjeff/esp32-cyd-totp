#ifndef TOUCH_HANDLER_H
#define TOUCH_HANDLER_H

void handle_touch();
void handle_pin_input(int x, int y);
void handle_settings_input(int x, int y);
void handle_secret_confirm_input(int x, int y);
void handle_secret_display_input(int x, int y);
void handle_location_input(int x, int y);
void handle_time_input(int x, int y);
void handle_date_input(int x, int y);
bool point_in_rect(int px, int py, int rx, int ry, int rw, int rh);
String generate_random_secret();
void update_system_datetime();

#endif
