#include "generic_sort.h"
#include <string.h>

static char *element_at(void *base, size_t size, size_t index){
    return (char *)base + index * size;
}

static void mergesort_rec(void *base, size_t left,
                size_t right, size_t size, char * tmp,
                int (*cmp)(const void*, const void*)){
    
    if(right - left < 2) return;

    size_t mid = left + (right -left)/2;

    mergesort_rec(base, left, mid, size, tmp, cmp);
    mergesort_rec(base, mid, right, size, tmp, cmp);

    memcpy(tmp, element_at(base, size, left), (right -left) * size);
    
    size_t i = 0;
    size_t j = mid  - left;
    size_t k = left;
}

void mergesort_g(void *base, size_t nmemb, size_t size,
                int (*cmp)(const void *, const void *)){
    (void)base;
    (void)nmemb;
    (void)size;
    (void)cmp;
}