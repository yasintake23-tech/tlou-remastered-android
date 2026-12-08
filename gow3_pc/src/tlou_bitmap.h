/* SPDX-License-Identifier: GPL-2.0-or-later */
#ifndef TLOU_BITMAP_H
#define TLOU_BITMAP_H
#include <stdint.h>
static inline void tlou_bitmap_set(uint64_t *map,uint64_t first,uint64_t count,int used) {
    while(count) {
        unsigned bit=(unsigned)(first%64);
        unsigned n=(unsigned)(count<64-bit?count:64-bit);
        uint64_t mask=n==64?UINT64_MAX:((UINT64_C(1)<<n)-1)<<bit;
        if(used) map[first/64]|=mask; else map[first/64]&=~mask;
        first+=n; count-=n;
    }
}
static inline uint64_t tlou_bitmap_find(const uint64_t *map,uint64_t total,uint64_t pages) {
    if(!pages || pages>total) return UINT64_MAX;
    uint64_t run=0,p=0;
    while(p<total) {
        if(p%64==0 && total-p>=64) {
            uint64_t word=map[p/64];
            if(word==UINT64_MAX) {run=0;p+=64;continue;}
            if(!word) {
                if(pages-run<=64) return p-run;
                run+=64;p+=64;continue;
            }
        }
        run=(map[p/64]>>(p%64))&1?0:run+1;
        if(run==pages) return p+1-pages;
        ++p;
    }
    return UINT64_MAX;
}
#endif
