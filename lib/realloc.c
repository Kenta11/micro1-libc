#include <string.h>
#include "heap.h"

void *realloc(void *p, size_t n)
{
    void *q;
    unsigned old;

    if (!p)
        return malloc(n);
    old = ((unsigned *)p)[-1];
    if (n <= old)
        return p;
    q = malloc(n);
    if (q) {
        memcpy(q, p, old);
        free(p);
    }
    return q;
}
