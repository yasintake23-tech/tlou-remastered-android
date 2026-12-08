/* SPDX-License-Identifier: GPL-2.0-or-later */
#include "../src/tlou_bitmap.h"
#include <assert.h>
#include <string.h>
static uint64_t reference(const uint64_t *map,uint64_t total,uint64_t pages) {
    if(!pages||pages>total)return UINT64_MAX;
    uint64_t run=0;
    for(uint64_t p=0;p<total;++p) {
        run=(map[p/64]>>(p%64))&1?0:run+1;
        if(run==pages)return p+1-pages;
    }
    return UINT64_MAX;
}
int main(void) {
    uint64_t a[5]={0},b[5]={0},rng=1234567;
    for(unsigned i=0;i<20000;++i) {
        rng=rng*UINT64_C(6364136223846793005)+1;
        unsigned start=(unsigned)(rng>>32)%319;
        unsigned count=(unsigned)(rng>>16)%(320-start);
        int used=(int)(rng>>63);
        tlou_bitmap_set(a,start,count,used);
        for(unsigned p=start;p<start+count;++p)
            if(used)b[p/64]|=UINT64_C(1)<<(p%64);else b[p/64]&=~(UINT64_C(1)<<(p%64));
        assert(!memcmp(a,b,sizeof(a)));
        unsigned pages=(unsigned)rng%320;
        assert(tlou_bitmap_find(a,319,pages)==reference(b,319,pages));
    }
    memset(a,0,sizeof(a));
    assert(tlou_bitmap_find(a,320,320)==0);
    tlou_bitmap_set(a,0,64,1);
    assert(tlou_bitmap_find(a,320,128)==64);
    tlou_bitmap_set(a,63,2,0);
    assert(tlou_bitmap_find(a,320,257)==63);
}
