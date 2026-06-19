#ifndef INCLUDE_VARS_H
#define INCLUDE_VARS_H

typedef struct {
    char name[32];
    char value[128];
} var_t;

extern var_t vars[100];

void setvar(char *name, char *value);
//char *name
char *getvar(char *name);

#endif //INCLUDE_VARS_H