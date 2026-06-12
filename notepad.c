#include "fb.h"
#include "keyboard.h"
#include "io.h"

//static int direction;
//static int next_direction;

//static unsigned int seed = 1234;
typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned char fg;
    unsigned char bg;
    char c;
} point;
point a;
char *FB = (char *)0x000B8000;
char c;
void move_cursor(signed short pos) {
    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
    outb(FB_DATA_PORT, ((pos >> 8) & 0x00FF));
    outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
    outb(FB_DATA_PORT, pos & 0x00FF);
}
int minesweeper() {
    point a;
    a.x = 36;
    a.y = 1;
    a.c = '\0';
    a.fg = 0;
    a.bg = 15;
    int running = 1;
    char c;
    int last_x;
    int last_y;
    while (running) {
        c = keyboard_get_char();
        FB[a.y * 160 + a.x * 2] = a.c;
        FB[a.y * 160 + a.x * 2 + 1] = ((a.bg & 0x0F) << 4) | (a.fg & 0x0F);
        last_x = a.x;
        last_y = a.y;
        switch (c) {
            case 'w':
                if (a.y > 1) {
                    a.y--;
                }
                break;
            case 'a':
                if (a.x > 1) {
                    a.x--;
                }
                break;
            case 's':
                if (a.y < 25) {
                    a.y++;
                }
                break;
            case 'd':
                if (a.x < 80) {
                    a.x++;
                }
                break;
            case 27:
                running = 0;
            default:
                continue;
        }
        FB[last_y * 160 + last_x * 2] = 0x20;
        FB[last_y * 160 + last_x * 2 + 1] = 0x0F;
    }
    return 0;
}
int notepad() {
    a.x = 0;
    a.y = 1;
    a.fg = 15;
    a.bg = 0;
    fb_clear();
    move_cursor(0);
    for (int i = 0; i < 81; i++) {
        if (i != 32) {
            fb_putc('\xDB');
        } else {
            fb_write_cell(32,'A',0,15);
            fb_write_cell(34,'l',0,15);
            fb_write_cell(36,'i',0,15);
            fb_write_cell(38,'n',0,15);
            fb_write_cell(40,'t',0,15);
            fb_write_cell(42,'o',0,15);
            fb_write_cell(44,'s',0,15);
            fb_write_cell(46,'h',0,15);
            fb_write_cell(48,' ',0,15);
            fb_write_cell(50,'N',0,15);
            fb_write_cell(52,'o',0,15);
            fb_write_cell(54,'t',0,15);
            fb_write_cell(56,'e',0,15);
            fb_write_cell(58,'p',0,15);
            fb_write_cell(60,'a',0,15);
            fb_write_cell(62,'d',0,15);
        }
    }
    int running = 1;
    while (running) {
        c = keyboard_get_char();
        switch (c) {
            case 27:
            fb_clear();
            running = 0;
            break;
            case '\n':
            if (a.y < 24){
                a.y++;
                a.x = 0;
                move_cursor( 80 * a.y + a.x);
            }
            break;
            case '\b':
                if (a.x > 0) {
                    a.x--;
                    FB[a.y * 160 + a.x * 2] = '\0';
                    move_cursor( 80 * a.y + a.x);
                }
            break;
            case 'w':
            minesweeper();
            break;
            case 0: continue;
            default:
            a.c = c;
            FB[a.y * 160 + a.x * 2] = a.c;
            a.x++;
            FB[a.y * 160 + a.x * 2 + 1] = ((a.bg & 0x0F) << 4) | (a.fg & 0x0F);
            move_cursor( 80 * a.y + a.x);
        }
    }
    fb_puts("Alintosh Notepad v1.0.0a\n");
    return 0;
}