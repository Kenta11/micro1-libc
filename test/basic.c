#include <stdio.h>

int main(void)
{
    puts("hello, micro-1");
    printf("%d %d %d %u\n", 0, -1, -32767 - 1, 65535u);
    printf("[%5d] [%05d] [%x] [%04x]\n", -42, -42, 48879u, 255);
    printf("%c%c %s %%\n", 'o', 'k', "string");
    puts("done");
    return 0;
}
