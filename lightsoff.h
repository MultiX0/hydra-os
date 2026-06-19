#ifndef INCLUDE_LIGHTSOFF_H
#define INCLUDE_LIGHTSOFF_H

typedef struct {
    int x;  // 0-4
    int y;  // 0-4
} cursor;

#define COLOR_ON  15
#define COLOR_OFF 8
#define COLOR_CURSOR_BG 4

int lightsoff(void);

#endif