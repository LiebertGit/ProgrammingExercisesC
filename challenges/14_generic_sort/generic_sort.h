#ifndef GENERIC_SORT_H
#define GENERIC_SORT_H

#include <stddef.h>

void mergesort_g(void *base, size_t nmemb, size_t size,
                int (*cmp)(const void *, const void *));

#endif

