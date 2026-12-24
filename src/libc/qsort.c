#include <stdlib.h>

static void exchange(unsigned char *a, unsigned char *b, size_t n) {
    while (n--) {
        unsigned char t = *a;
        *a++ = *b;
        *b++ = t;
    }
}

// Max heap. Restrict child arithmetic to interior nodes to avoid size_t overflow.
static void sink(unsigned char *a, size_t root, size_t n, size_t width,
                 int (*cmp)(const void *, const void *)) {
    while (root < n / 2) {
        size_t child = 2 * root + 1;
        if (child + 1 < n && cmp(a + child * width, a + (child + 1) * width) < 0)
            child++;
        if (cmp(a + root * width, a + child * width) >= 0)
            break;
        exchange(a + root * width, a + child * width, width);
        root = child;
    }
}
void qsort(void *base, size_t n, size_t width, int (*cmp)(const void *, const void *)) {
    unsigned char *a = base;
    for (size_t i = n / 2; i;)
        sink(a, --i, n, width, cmp);
    while (n > 1) {
        exchange(a, a + (--n) * width, width);
        sink(a, 0, n, width, cmp);
    }
}
