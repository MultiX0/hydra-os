#ifndef INCLUDE_TYPES_H
#define INCLUDE_TYPES_H

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef unsigned int size_t;

void int_to_str(int num, char *str);
int strncmp(const char *s1, const char *s2, int n);
int strlength(const char *s);
char **strsplit(char *str, char *delim);
int str_startswith(const char *s1, const char *s2);
void strcopy(char *dst, char *src);

#endif //INCLUDE_TYPES_H