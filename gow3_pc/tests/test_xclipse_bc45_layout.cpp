// SPDX-License-Identifier: GPL-2.0-or-later
#include "../gpu/shadps4/video_core/texture_cache/xclipse_bc_formats.h"
#include <cassert>
#include <cstdint>
#include <vector>
#include <random>
using namespace VideoCore::Xclipse;
// CPU model of the V7 shader's indexing; bcdec supplies the reference values.
static unsigned channel(const std::uint8_t* src,unsigned pixel) {
    std::uint64_t word=0;
    for(unsigned i=0;i<8;++i) word|=std::uint64_t(src[i])<<(8*i);
    const unsigned a=src[0],b=src[1],idx=(word>>(16+3*pixel))&7;
    if(idx==0) return a;
    if(idx==1) return b;
    if(a>b) return ((8-idx)*a+(idx-1)*b)/7;
    if(idx>=6) return idx==6?0:255;
    return ((6-idx)*a+(idx-1)*b)/5;
}
int main() {
    std::mt19937 random{123};
    for(unsigned c:{1u,2u}) for(unsigned w:{1u,4u,5u,13u,32u})
    for(unsigned h:{1u,3u,4u,5u,9u,32u}) for(unsigned layers:{1u,3u}) {
        const unsigned groups=(w+3)/4, rows=(h+3)/4, pitch=groups+2;
        const unsigned slice=pitch*(rows+1)*8*c;
        std::vector<std::uint8_t> src(slice*layers), actual(groups*4*h*layers*c,0xcd),
                                  expected(actual.size());
        for(auto& b:src) b=static_cast<std::uint8_t>(random());
        for(unsigned id=0;id<groups*rows*layers;++id) {
            const unsigned x=id%groups,y=(id/groups)%rows,l=id/(groups*rows);
            const auto* b=src.data()+l*slice+(y*pitch+x)*8*c;
            for(unsigned row=0;row<4 && y*4+row<h;++row)
                for(unsigned i=0;i<4;++i) for(unsigned k=0;k<c;++k)
                    actual[((l*h+y*4+row)*groups*4+x*4+i)*c+k]=
                        static_cast<std::uint8_t>(channel(b+8*k,row*4+i));
        }
        for(unsigned l=0;l<layers;++l) {
            const auto size=groups*4*h*c;
            assert(DecodeSlice(c==1?BC::Four:BC::Five,src.data()+l*slice,slice,pitch,
                               groups*4,h,expected.data()+l*size,size));
        }
        assert(actual==expected);
    }
}