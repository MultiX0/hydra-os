#ifndef INCLUDE_KEYBOARD_H
#define INCLUDE_KEYBOARD_H

#include "types.h"

/* ============================================
   تعريفات المفاتيح الخاصة (Key Codes)
   ============================================ */

/* مفاتيح التحكم الأساسية */
#define KEY_ESC         1
#define KEY_ENTER       2
#define KEY_BACKSPACE   3
#define KEY_TAB         4
#define KEY_SPACE       5
#define KEY_CAPS_LOCK   6
#define KEY_NUM_LOCK    7
#define KEY_SCROLL_LOCK 8

#define KEY_UP          128
#define KEY_DOWN        129
#define KEY_LEFT        130
#define KEY_RIGHT       131
#define KEY_HOME        132
#define KEY_END         133
#define KEY_PAGE_UP     134
#define KEY_PAGE_DOWN   135
#define KEY_INSERT      136
#define KEY_DELETE      137
#define KEY_F1          138
#define KEY_F2          139
#define KEY_F3          140
#define KEY_F4          141
#define KEY_F5          142
#define KEY_F6          143
#define KEY_F7          144
#define KEY_F8          145
#define KEY_F9          146
#define KEY_F10         147
#define KEY_F11         148
#define KEY_F12         149

#define KEY_LEFT_SHIFT  150
#define KEY_RIGHT_SHIFT 151
#define KEY_LEFT_CTRL   152
#define KEY_RIGHT_CTRL  153
#define KEY_LEFT_ALT    154
#define KEY_RIGHT_ALT   155
#define KEY_LEFT_WIN    156
#define KEY_RIGHT_WIN   157
#define KEY_MENU        158
#define KEY_PRINT_SCREEN 159
#define KEY_PAUSE       160

#define KEY_KP_ENTER    161
#define KEY_KP_SLASH    162
#define KEY_KP_STAR     163
#define KEY_KP_MINUS    164
#define KEY_KP_PLUS     165
#define KEY_KP_0        166
#define KEY_KP_1        167
#define KEY_KP_2        168
#define KEY_KP_3        169
#define KEY_KP_4        170
#define KEY_KP_5        171
#define KEY_KP_6        172
#define KEY_KP_7        173
#define KEY_KP_8        174
#define KEY_KP_9        175
#define KEY_KP_DOT      176

/* حالة مفاتيح التعديل */
typedef struct {
    uint8_t left_shift:1;
    uint8_t right_shift:1;
    uint8_t left_ctrl:1;
    uint8_t right_ctrl:1;
    uint8_t left_alt:1;
    uint8_t right_alt:1;
    uint8_t caps_lock:1;
    uint8_t num_lock:1;
    uint8_t scroll_lock:1;
} keyboard_modifiers_t;

/* دوال API */
void keyboard_init(void);
void keyboard_handle_interrupt(unsigned char scan_code);
int keyboard_key_available(void);
uint16_t keyboard_get_key(void);
keyboard_modifiers_t keyboard_get_modifiers(void);
int keyboard_is_key_pressed();
int keyboard_is_numlock_on(void);
int keyboard_is_ctrl_pressed(void);
const char* keyboard_key_to_string(uint16_t key_code);

#endif /* INCLUDE_KEYBOARD_H */