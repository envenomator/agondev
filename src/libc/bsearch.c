#include <stdlib.h>
void *bsearch(const void *key, const void *base, size_t count, size_t size,
              int (*compare)(const void *, const void *)) {
    const unsigned char *first = base;
    while (count) {
        size_t mid = count / 2;
        const unsigned char *p = first + mid * size;
        int order = compare(key, p);
        if (order == 0)
            return (void *)p;
        if (order < 0)
            count = mid;
        else {
            first = p + size;
            count -= mid + 1;
        }
    }
    return NULL;
}
