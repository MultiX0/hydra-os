#ifndef INCLUDE_NOTEPAD_H
#define INCLUDE_NOTEPAD_H
typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned char fg;
    unsigned char bg;
    char c;
} point;
int notepad();
void putc(point a);

#endif //INCLUDE_BREAKOUT_H