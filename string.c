#include "types.h"
void int_to_str(int num, char *str) {
    int i = 0;
    int is_negative = 0;
    
    if (num == 0) {
        str[0] = '0';
        str[1] = '\0';
        return;
    }
    
    if (num < 0) {
        is_negative = 1;
        num = -num;
    }
    
    while (num > 0) {
        str[i++] = '0' + (num % 10);
        num /= 10;
    }
    
    if (is_negative) {
        str[i++] = '-';
    }
    
    str[i] = '\0';
    
    /* Reverse the string */
    int start = 0;
    int end = i - 1;
    while (start < end) {
        char temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

int strncmp(const char *s1, const char *s2, int n)
{
    while (n > 0 && *s1 && (*s1 == *s2)) {
        s1++;
        s2++;
        n--;
    }

    if (n == 0)
        return 0;

    return *(unsigned char *)s1 - *(unsigned char *)s2;
}

int strlength(const char *s)
{
    int n = 0;
    while (*s++) n++;
    return n;
}

int str_startswith(const char *s1, const char *s2)
{
    while (*s2) {
        if (*s1 != *s2)
            return 0;

        s1++;
        s2++;
    }

    return 1;
}

#define MAX_PARTS 32

char **strsplit(char *str, char *delim)
{
    static char *parts[MAX_PARTS];

    int count = 0;
    int delim_len = strlength(delim);

    parts[count++] = str;

    while (*str && count < MAX_PARTS - 1) {

        if (strncmp(str, delim, delim_len) == 0) {

            *str = '\0';

            str += delim_len;

            parts[count++] = str;

            continue;
        }

        str++;
    }

    parts[count] = 0;

    return parts;
}

void strcopy(char *dst, char *src)
{
    int i = 0;

    while (src[i])
    {
        dst[i] = src[i];
        i++;
    }

    dst[i] = 0;
}

int strcomp(const char *s1, const char *s2) {
     while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(unsigned char *)s1 - *(unsigned char *)s2;
}