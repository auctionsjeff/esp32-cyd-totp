#ifndef DISPLAY_H
#define DISPLAY_H

void draw_main_screen();
void update_totp_display();
void draw_qr_code(const String& data);
void draw_button(Button btn, bool pressed = false);
void draw_keypad();

#endif
