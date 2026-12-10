#include <stdlib.h>

struct block {
    unsigned size;
    struct block *next;
};

extern struct block *__freelist;
