#ifndef _STDIO_H
#define _STDIO_H

#include <stddef.h>

#define EOF (-1)

int putchar(int c);
int getchar(void);
int puts(const char *s);
int printf(const char *format, ...);

#endif
