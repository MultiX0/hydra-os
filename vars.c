#include "vars.h"
#include "types.h"
#include "fb.h"
var_t vars[100];
void setvar(char *name, char *value)
{
    for (int i = 0; i < 100; i++)
    {
        if (vars[i].name[0] == 0)
        {
            strcopy(vars[i].name, name);
            strcopy(vars[i].value, value);
            break;
        }

        if (strncmp(vars[i].name, name, strlength(name) + 1) == 0)
        {
            strcopy(vars[i].value, value);
            break;
        }
    }
    fb_puts("saved=");
    fb_puts(vars[0].name);
    fb_puts(":");
    fb_puts(vars[0].value);
    fb_puts("\n");
}

char *getvar(char *name)
{
    for (int i = 0; i < 100; i++)
    {
        if (vars[i].name[0] != 0)
        {
            if (strncmp(vars[i].name, name, strlength(name) + 1) == 0)
            {
                return vars[i].value;
            }
        }
    }

    return 0;
}
void vars_init(int start, int end) {
    start = start;
    end = end;
}