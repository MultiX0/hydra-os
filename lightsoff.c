#include "lightsoff.h"
#include "notepad.h"
#include "keyboard.h"
#include "fb.h"

/* ============================================
   تعريفات الألوان
   ============================================ */
#define COLOR_ON       15    // أبيض
#define COLOR_OFF      8     // رمادي
#define COLOR_CURSOR_BG 4    // أحمر

/* ============================================
   متغيرات اللعبة
   ============================================ */
unsigned char grid[5][5];
struct {
    int x;
    int y;
} pointer;

/* ============================================
   دوال مساعدة
   ============================================ */

void clear_line(int y) {
    point attr;
    attr.fg = 7;
    attr.bg = 0;
    attr.y = y;
    
    for (int x = 0; x < 80; x++) {
        attr.x = x;
        attr.c = ' ';
        putc(attr);
    }
}

/* ============================================
   دوال اللعبة
   ============================================ */

void init_grid(void) {
    // تهيئة الشبكة بنمط رقعة شطرنج
    for (int y = 0; y < 5; y++) {
        for (int x = 0; x < 5; x++) {
            grid[y][x] = (x + y) % 2;
        }
    }
    pointer.x = 2;
    pointer.y = 2;
}

void draw_grid(void) {
    // مسح منطقة الشبكة أولاً (لإعادة الرسم بشكل نظيف)
    point clear;
    clear.fg = 0;
    clear.bg = 0;
    clear.c = ' ';
    for (int y = 1; y < 9; y++) {
        for (int x = 4; x < 11; x++) {
            clear.x = x;
            clear.y = y;
            putc(clear);
        }
    }
    
    // رسم الشبكة
    for (int y = 0; y < 5; y++) {
        for (int x = 0; x < 5; x++) {
            int screen_x = x + 5;
            int screen_y = y + 2;
            
            point attr;
            attr.x = screen_x;
            attr.y = screen_y;
            attr.c = grid[y][x] ? '#' : '.';
            attr.fg = grid[y][x] ? COLOR_ON : COLOR_OFF;
            attr.bg = 0;
            
            if (x == pointer.x && y == pointer.y) {
                attr.bg = COLOR_CURSOR_BG;
                attr.fg = 15;
            }
            
            putc(attr);
        }
    }
    
    // رسم الإطار
    point border;
    border.fg = 7;
    border.bg = 0;
    
    // الحدود الأفقية
    for (int x = 0; x < 7; x++) {
        border.x = x + 4;
        border.y = 1;
        border.c = '-';
        putc(border);
        border.y = 8;
        putc(border);
    }
    
    // الحدود العمودية
    for (int y = 0; y < 7; y++) {
        border.x = 4;
        border.y = y + 1;
        border.c = '|';
        putc(border);
        border.x = 10;
        putc(border);
    }
    
    // الزوايا
    border.x = 4; border.y = 1; border.c = '+'; putc(border);
    border.x = 10; border.y = 1; border.c = '+'; putc(border);
    border.x = 4; border.y = 8; border.c = '+'; putc(border);
    border.x = 10; border.y = 8; border.c = '+'; putc(border);
}

void toggle_light(int x, int y) {
    if (x < 0 || x >= 5 || y < 0 || y >= 5) return;
    
    grid[y][x] = !grid[y][x];
    
    if (y > 0) grid[y-1][x] = !grid[y-1][x];
    if (y < 4) grid[y+1][x] = !grid[y+1][x];
    if (x > 0) grid[y][x-1] = !grid[y][x-1];
    if (x < 4) grid[y][x+1] = !grid[y][x+1];
}

int check_win(void) {
    for (int y = 0; y < 5; y++) {
        for (int x = 0; x < 5; x++) {
            if (grid[y][x] == 1) return 0;
        }
    }
    return 1;
}

void show_instructions(void) {
    point attr;
    attr.fg = 7;
    attr.bg = 0;
    
    const char* instructions[] = {
        "Controls:",
        "  Arrow Keys/WASD - Move cursor",
        "  SPACE - Toggle light",
        "  R or F2 - Reset puzzle",
        "  ESC - Quit",
        "  Ctrl+Q - Force quit",
        ""
    };
    
    for (int i = 0; instructions[i][0] != '\0'; i++) {
        attr.y = 10 + i;
        attr.x = 0;
        const char* s = instructions[i];
        while (*s) {
            attr.c = *s++;
            putc(attr);
            attr.x++;
        }
    }
}

void show_game_status(int moves) {
    point attr;
    attr.fg = 7;
    attr.bg = 0;
    attr.y = 0;
    
    // مسح السطر العلوي بالكامل
    for (int x = 0; x < 80; x++) {
        attr.x = x;
        attr.c = ' ';
        putc(attr);
    }
    
    // عرض العنوان
    attr.y = 0;
    attr.x = 0;
    const char* title = "Alintosh Lightsoff Game V1.0";
    while (*title) {
        attr.c = *title++;
        putc(attr);
        attr.x++;
    }
    
    // عرض عدد الحركات
    attr.x = 30;
    const char* moves_label = "Moves: ";
    while (*moves_label) {
        attr.c = *moves_label++;
        putc(attr);
        attr.x++;
    }
    
    // عرض الرقم
    if (moves == 0) {
        attr.c = '0';
        putc(attr);
        attr.x++;
    } else {
        char temp[16];
        int i = 0;
        int n = moves;
        while (n > 0) {
            temp[i++] = '0' + (n % 10);
            n /= 10;
        }
        while (i > 0) {
            attr.c = temp[--i];
            putc(attr);
            attr.x++;
        }
    }
    
    // عرض حالة NumLock (مع مسح المنطقة أولاً)
    for (int x = 45; x < 65; x++) {
        attr.x = x;
        attr.c = ' ';
        putc(attr);
    }
    
    attr.x = 45;
    const char* numlock_status = keyboard_is_numlock_on() ? "NumLock: ON " : "NumLock: OFF";
    while (*numlock_status) {
        attr.c = *numlock_status++;
        putc(attr);
        attr.x++;
    }
}

void show_win_message(void) {
    // مسح الشاشة أولاً
    point clear;
    clear.fg = 0;
    clear.bg = 0;
    clear.c = ' ';
    for (int y = 0; y < 25; y++) {
        for (int x = 0; x < 80; x++) {
            clear.x = x;
            clear.y = y;
            putc(clear);
        }
    }
    
    point attr;
    attr.fg = 10;
    attr.bg = 0;
    attr.y = 12;
    attr.x = 10;
    
    const char* msg = "Congratulations! You won!";
    while (*msg) {
        attr.c = *msg++;
        putc(attr);
        attr.x++;
    }
    
    attr.y = 14;
    attr.x = 15;
    attr.fg = 7;
    const char* msg2 = "Press any key to continue...";
    while (*msg2) {
        attr.c = *msg2++;
        putc(attr);
        attr.x++;
    }
}

/* ============================================
   الدالة الرئيسية للعبة
   ============================================ */

int lightsoff(void) {
    // مسح الشاشة
    point clear;
    clear.fg = 0;
    clear.bg = 0;
    clear.c = ' ';
    for (int y = 0; y < 25; y++) {
        for (int x = 0; x < 80; x++) {
            clear.x = x;
            clear.y = y;
            putc(clear);
        }
    }
    
    // عرض التعليمات
    show_instructions();
    
    // تهيئة الشبكة
    init_grid();
    draw_grid();
    show_game_status(0);
    
    int running = 1;
    int move_counter = 0;
    int game_won = 0;
    
    while (running) {
        // قراءة جميع المفاتيح المتاحة
        while (keyboard_key_available()) {
            uint16_t key = keyboard_get_key();
            
            // معالجة المفتاح
            switch(key) {
                case KEY_ESC:
                    running = 0;
                    break;
                    
                case KEY_UP:
                case 'w':
                    if (pointer.y > 0) pointer.y--;
                    break;
                    
                case KEY_DOWN:
                case 's':
                    if (pointer.y < 4) pointer.y++;
                    break;
                    
                case KEY_LEFT:
                case 'a':
                    if (pointer.x > 0) pointer.x--;
                    break;
                    
                case KEY_RIGHT:
                case 'd':
                    if (pointer.x < 4) pointer.x++;
                    break;
                    
                case KEY_SPACE:
                    toggle_light(pointer.x, pointer.y);
                    move_counter++;
                    break;
                    
                case 'r':
                case KEY_F2:
                    init_grid();
                    move_counter = 0;
                    game_won = 0;
                    break;
                    
                case 'q':
                    if (keyboard_is_ctrl_pressed()) {
                        running = 0;
                    }
                    break;
                case KEY_LEFT_WIN:
                    fb_puts("hello!\n");
                    break;
            }
        }
        
        // تحديث العرض
        draw_grid();
        show_game_status(move_counter);
        
        // التحقق من الفوز
        if (check_win() && !game_won) {
            game_won = 1;
            show_win_message();
            
            // انتظار ضغطة مفتاح
            while (!keyboard_key_available()) {
                // انتظار
            }
            keyboard_get_key(); // استهلاك المفتاح
            
            // العودة إلى اللعبة
            running = 0;
        }
    }
    
    // العودة إلى الشاشة الرئيسية
    point clear2;
    clear2.fg = 0;
    clear2.bg = 0;
    clear2.c = ' ';
    for (int y = 0; y < 25; y++) {
        for (int x = 0; x < 80; x++) {
            clear2.x = x;
            clear2.y = y;
            putc(clear2);
        }
    }
    
    return 0;
}