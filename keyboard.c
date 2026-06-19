#include "serial.h"
#include "keyboard.h"

/* ============================================
   تعريفات
   ============================================ */

#define KEYBOARD_BUFFER_SIZE 32

/* ============================================
   جداول ASCII (Set 1 Scan Codes)
   ============================================ */

/* جدول ASCII للمفاتيح العادية (بدون Shift) */
static const char scan_code_ascii[] = {
    0,   27,  '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0,   'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0,   '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
    '*', 0,   ' '
};

/* جدول ASCII للمفاتيح العادية (مع Shift) */
static const char scan_code_shift_ascii[] = {
    0,   27,  '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b',
    '\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n',
    0,   'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~',
    0,   '|', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0,
    '*', 0,   ' '
};

/* ============================================
   متغيرات الحالة
   ============================================ */

static struct {
    uint16_t buffer[KEYBOARD_BUFFER_SIZE];
    int head;
    int tail;
    int count;
} key_queue;

static struct {
    uint8_t shift:1;      /* أي Shift (يسار أو يمين) */
    uint8_t ctrl:1;       /* أي Ctrl (يسار أو يمين) */
    uint8_t alt:1;        /* أي Alt (يسار أو يمين) */
    uint8_t caps_lock:1;
    uint8_t num_lock:1;
    uint8_t scroll_lock:1;
} modifiers = {0};

static uint8_t extended_mode = 0;

/* ============================================
   دوال مساعدة
   ============================================ */

static void enqueue_key(uint16_t key) {
    if (key_queue.count < KEYBOARD_BUFFER_SIZE) {
        key_queue.buffer[key_queue.head] = key;
        key_queue.head = (key_queue.head + 1) % KEYBOARD_BUFFER_SIZE;
        key_queue.count++;
    }
}

static int is_break_code(unsigned char scan_code) {
    return (scan_code & 0x80) != 0;
}

static unsigned char get_make_code(unsigned char scan_code) {
    return scan_code & 0x7F;
}

/* ============================================
   المناول الرئيسي
   ============================================ */

void keyboard_handle_interrupt(unsigned char scan_code) {
    /* تجاهل أكواد التحكم */
    if (scan_code == 0xFA || scan_code == 0xFC || scan_code == 0xAA) {
        return;
    }

    /* معالجة السكان كود الممتد (0xE0) */
    if (scan_code == 0xE0) {
        extended_mode = 1;
        return;
    }

    /* ========================================
       معالجة المفاتيح الممتدة (بعد 0xE0)
       ======================================== */
    if (extended_mode) {
        extended_mode = 0;
        uint8_t make_code = get_make_code(scan_code);
        int is_break = is_break_code(scan_code);

        if (!is_break) {
            switch(make_code) {
                case 0x48: enqueue_key(KEY_UP); break;
                case 0x50: enqueue_key(KEY_DOWN); break;
                case 0x4B: enqueue_key(KEY_LEFT); break;
                case 0x4D: enqueue_key(KEY_RIGHT); break;
                case 0x47: enqueue_key(KEY_HOME); break;
                case 0x4F: enqueue_key(KEY_END); break;
                case 0x49: enqueue_key(KEY_PAGE_UP); break;
                case 0x51: enqueue_key(KEY_PAGE_DOWN); break;
                case 0x52: enqueue_key(KEY_INSERT); break;
                case 0x53: enqueue_key(KEY_DELETE); break;
                case 0x1D: /* Right Ctrl */
                    modifiers.ctrl = 1;
                    break;
                case 0x38: /* Right Alt */
                    modifiers.alt = 1;
                    break;
                case 0x45: /* Num Lock */
                    modifiers.num_lock = 1;
                    break;
                case 0x46: /* Scroll Lock */
                    modifiers.scroll_lock = !modifiers.scroll_lock;
                    break;
                case 0x5B: /* Left Win */
                case 0x5C: /* Right Win */
                case 0x5D: /* Menu */
                    break;
                default:
                    break;
            }
        } else {
            /* تحرير المفاتيح الممتدة */
            switch(make_code) {
                case 0x1D: modifiers.ctrl = 0; break;
                case 0x38: modifiers.alt = 0; break;
                case 0x45: modifiers.num_lock = 0; break;
                default: break;
            }
        }
        return;
    }

    /* ========================================
       معالجة المفاتيح العادية (Set 1)
       ======================================== */
    uint8_t make_code = get_make_code(scan_code);
    int is_break = is_break_code(scan_code);

    /* ========================================
       معالجة مفاتيح التعديل (Shift, Ctrl, Alt)
       ======================================== */
    if (make_code == 0x2A || make_code == 0x36) { /* Left Shift أو Right Shift */
        modifiers.shift = !is_break;
        return;
    }

    if (make_code == 0x1D) { /* Left Ctrl */
        modifiers.ctrl = !is_break;
        return;
    }

    if (make_code == 0x38) { /* Left Alt */
        modifiers.alt = !is_break;
        return;
    }

    if (make_code == 0x3A) { /* Caps Lock */
        if (!is_break) {
            modifiers.caps_lock = !modifiers.caps_lock;
        }
        return;
    }

    if (make_code == 0x45) { /* Caps Lock */
        if (!is_break) {
            modifiers.num_lock = !modifiers.num_lock;
        }
        return;
    }

    /* إذا كان المفتاح مرفوعاً (Break code) نتجاهل */
    if (is_break) {
        return;
    }

    /* ========================================
       معالجة مفاتيح F1-F12
       ======================================== */
    if (make_code >= 0x3B && make_code <= 0x44) {
        uint16_t key = KEY_F1 + (make_code - 0x3B);
        enqueue_key(key);
        return;
    }

    if (make_code == 0x57) {
        enqueue_key(KEY_F11);
        return;
    }

    if (make_code == 0x58) {
        enqueue_key(KEY_F12);
        return;
    }

    /* ========================================
       معالجة المفاتيح العادية
       ======================================== */
    if (make_code < sizeof(scan_code_ascii)) {
        char c = 0;
        
        /* اختيار الجدول المناسب */
        if (modifiers.shift) {
            c = scan_code_shift_ascii[make_code];
        } else {
            c = scan_code_ascii[make_code];
        }
        
        /* معالجة Caps Lock للحروف فقط */
        if (modifiers.caps_lock) {
            if (c >= 'a' && c <= 'z') {
                c = c - 32;  /* تحويل إلى حرف كبير */
            } else if (c >= 'A' && c <= 'Z') {
                c = c + 32;  /* تحويل إلى حرف صغير */
            }
        }
        
        /* إرسال الحرف */
        if (c != 0) {
            enqueue_key((uint16_t)c);
        }
    }
}

/* ============================================
   دوال API العامة
   ============================================ */

void keyboard_init(void) {
    key_queue.head = 0;
    key_queue.tail = 0;
    key_queue.count = 0;
    extended_mode = 0;
    
    modifiers.shift = 0;
    modifiers.ctrl = 0;
    modifiers.alt = 0;
    modifiers.caps_lock = 0;
    modifiers.num_lock = 0;
    modifiers.scroll_lock = 0;
}

int keyboard_key_available(void) {
    return key_queue.count > 0;
}

uint16_t keyboard_get_key(void) {
    if (key_queue.count == 0) return 0;
    
    uint16_t key = key_queue.buffer[key_queue.tail];
    key_queue.tail = (key_queue.tail + 1) % KEYBOARD_BUFFER_SIZE;
    key_queue.count--;
    return key;
}

char keyboard_get_char(void) {
    uint16_t key = keyboard_get_key();
    if (key < 128) return (char)key;
    return 0;
}

int keyboard_is_shift_pressed(void) {
    return modifiers.shift;
}

int keyboard_is_ctrl_pressed(void) {
    return modifiers.ctrl;
}

int keyboard_is_alt_pressed(void) {
    return modifiers.alt;
}

int keyboard_is_capslock_on(void) {
    return modifiers.caps_lock;
}

int keyboard_is_numlock_on(void) {
    if (modifiers.num_lock) {
        serial_write("Numlock!\n",9);
    }
    return modifiers.num_lock;
}