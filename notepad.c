#include "fb.h"
#include "keyboard.h"
#include "io.h"
#include "notepad.h"
#include "lightsoff.h"

char *FB = (char *)0x000B8000;
char c;
point a;
void move_cursor(signed short pos) {
    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
    outb(FB_DATA_PORT, ((pos >> 8) & 0x00FF));
    outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
    outb(FB_DATA_PORT, pos & 0x00FF);
}
void putc(point a) {
    FB[a.y * 160 + a.x * 2] = a.c;
    FB[a.y * 160 + a.x * 2 + 1] = ((a.bg & 0x0F) << 4) | (a.fg & 0x0F);
}
int notepad() {
    a.x = 0;
    a.y = 1;
    a.fg = 15;
    a.bg = 0;
    fb_clear();
    move_cursor(0);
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
    int running = 1;
    while (running) {
        c = keyboard_get_key();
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
            case 0: continue;
            case 'w':
            lightsoff();
            break;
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