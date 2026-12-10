#include <string.h>
#include "heap.h"

void *calloc(size_t count, size_t size)
{
    void *p;

    if (size && count > 65535u / size)
        return 0;
    p = malloc(count * size);
    if (p)
        memset(p, 0, count * size);
    return p;
}
