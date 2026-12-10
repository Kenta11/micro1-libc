#include "heap.h"

#define STACK_RESERVE 1024u

extern unsigned __end[];

static unsigned *top;

void *malloc(size_t n)
{
    struct block *b, *rest, **p;
    unsigned limit, marker;

    if (n == 0)
        n = 1;
    for (p = &__freelist; (b = *p) != 0; p = &b->next)
        if (b->size >= n) {
            if (b->size >= n + 2) {
                rest = (struct block *)((unsigned *)&b->next + n);
                rest->size = b->size - n - 1;
                rest->next = b->next;
                b->size = n;
                *p = rest;
            } else
                *p = b->next;
            return &b->next;
        }
    if (!top)
        top = __end;
    limit = (unsigned)&marker - STACK_RESERVE;
    if ((unsigned)top >= limit || n >= limit - (unsigned)top)
        return 0;
    b = (struct block *)top;
    b->size = n;
    top += n + 1;
    return &b->next;
}
