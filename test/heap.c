#include <stdlib.h>
#include <string.h>
#include "check.h"

struct node { int value; struct node *next; };

int main(void)
{
    struct node *head = 0, *n;
    int i, sum = 0, rounds;
    char *a, *b, *c;

    for (i = 1; i <= 100; i++) {
        n = malloc(sizeof *n);
        CHECK(n != 0);
        n->value = i;
        n->next = head;
        head = n;
    }
    for (n = head; n; n = n->next)
        sum += n->value;
    CHECK(sum == 5050);
    while (head) {
        n = head->next;
        free(head);
        head = n;
    }
    for (rounds = 0; rounds < 20; rounds++) {
        a = malloc(4000);
        b = malloc(8000);
        c = calloc(100, 20);
        CHECK(a && b && c && c[0] == 0 && c[1999] == 0);
        memset(a, 1, 4000);
        memset(b, 2, 8000);
        CHECK(a[3999] == 1 && c[0] == 0);
        free(b);
        free(a);
        free(c);
    }
    a = malloc(10);
    strcpy(a, "hello");
    a = realloc(a, 1000);
    CHECK(a && strcmp(a, "hello") == 0);
    CHECK(malloc(65000u) == 0);
    for (i = 0; malloc(1000); i++)
        ;
    CHECK(i > 40 && i < 66);
    return DONE();
}
