#include "heap.h"

struct block *__freelist;

static int adjacent(struct block *a, struct block *b)
{
    return (unsigned *)&a->next + a->size == (unsigned *)b;
}

static void merge(struct block *a)
{
    struct block *b = a->next;

    if (b && adjacent(a, b)) {
        a->size += b->size + 1;
        a->next = b->next;
    }
}

void free(void *p)
{
    struct block *b, *prev = 0, *next = __freelist;

    if (!p)
        return;
    b = (struct block *)((unsigned *)p - 1);
    while (next && next < b)
        prev = next, next = next->next;
    b->next = next;
    merge(b);
    if (prev) {
        prev->next = b;
        merge(prev);
    } else
        __freelist = b;
}
