#ifndef _STDLIB_H
#define _STDLIB_H

#include <stddef.h>

void exit(int status);
void *malloc(size_t n);
void *calloc(size_t count, size_t size);
void *realloc(void *p, size_t n);
void free(void *p);

#endif
