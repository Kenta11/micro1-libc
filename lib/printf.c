#include <stdarg.h>
#include <stdio.h>

static unsigned divide(unsigned *hi, unsigned *lo, unsigned base)
{
    unsigned a, b, r;

    a = *hi >> 8;
    r = a % base;
    a /= base;
    b = r << 8 | (*hi & 255);
    r = b % base;
    *hi = a << 8 | b / base;
    a = r << 8 | *lo >> 8;
    r = a % base;
    a /= base;
    b = r << 8 | (*lo & 255);
    r = b % base;
    *lo = a << 8 | b / base;
    return r;
}

static int number(unsigned hi, unsigned lo, unsigned base, int negative, int width, int zero)
{
    char buf[33];
    int n = 0, len, count = 0;

    do
        buf[n++] = "0123456789abcdef"[divide(&hi, &lo, base)];
    while (hi | lo);
    len = n + negative;
    if (negative && zero)
        putchar('-'), count++;
    for (; len < width; len++, count++)
        putchar(zero ? '0' : ' ');
    if (negative && !zero)
        putchar('-'), count++;
    while (n)
        putchar(buf[--n]), count++;
    return count;
}

int printf(const char *format, ...)
{
    va_list ap;
    int count = 0;

    va_start(ap, format);
    for (; *format; format++) {
        int width = 0, zero = 0, wide = 0;

        if (*format != '%') {
            putchar(*format);
            count++;
            continue;
        }
        if (*++format == '0')
            zero = 1, format++;
        while (*format >= '0' && *format <= '9')
            width = width * 10 + *format++ - '0';
        if (*format == 'l')
            wide = 1, format++;
        switch (*format) {
        case 'd':
        case 'u':
        case 'x': {
            unsigned hi = 0, lo = va_arg(ap, unsigned);
            int negative = 0;

            if (wide)
                hi = va_arg(ap, unsigned);
            else if (*format == 'd' && (lo & 0x8000))
                hi = 0xFFFF;
            if (*format == 'd' && (hi & 0x8000)) {
                negative = 1;
                lo = 0u - lo;
                hi = ~hi + (lo == 0);
            }
            count += number(hi, lo, *format == 'x' ? 16 : 10, negative, width, zero);
            break;
        }
        case 'c':
            putchar(va_arg(ap, int));
            count++;
            break;
        case 's': {
            const char *s = va_arg(ap, char *);
            while (*s)
                putchar(*s++), count++;
            break;
        }
        default:
            putchar(*format);
            count++;
            break;
        }
    }
    va_end(ap);
    return count;
}
