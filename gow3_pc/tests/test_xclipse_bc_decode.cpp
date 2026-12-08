// SPDX-License-Identifier: GPL-2.0-or-later
#include "../gpu/shadps4/video_core/texture_cache/xclipse_bc_decode.h"
#include <array>
#include <cassert>
using namespace VideoCore::Xclipse;
int main() {
    std::array<std::uint8_t,8> src{70,0};
    std::array<std::uint8_t,16> out{};
    for(unsigned index=0; index<8; ++index) {
        std::uint64_t bits=0;
        for(unsigned i=0;i<16;++i) bits|=std::uint64_t(index)<<(3*i);
        for(unsigned i=0;i<6;++i) src[2+i]=bits>>(8*i);
        DecodeBC4(src.data(),out.data());
        const unsigned expected[]={70,0,60,50,40,30,20,10};
        for(auto x:out) assert(x==expected[index]);
    }
    src={0,100};
    for(unsigned index=0;index<8;++index) {
        std::uint64_t bits=0;
        for(unsigned i=0;i<16;++i) bits|=std::uint64_t(index)<<(3*i);
        for(unsigned i=0;i<6;++i) src[2+i]=bits>>(8*i);
        DecodeBC4(src.data(),out.data());
        const unsigned expected[]={0,100,20,40,60,80,0,255};
        for(auto x:out) assert(x==expected[index]);
    }
    std::array<std::uint8_t,16> two{10,0,0,0,0,0,0,0,200,0};
    std::array<std::uint8_t,32> rgba{};
    DecodeBC5(two.data(),rgba.data());
    for(unsigned i=0;i<16;++i) {assert(rgba[2*i]==10);assert(rgba[2*i+1]==200);}
    std::array<std::uint8_t,16> blocks{12,0,0,0,0,0,0,0,34,0};
    std::array<std::uint8_t,15> mip{};
    assert(DecodeMip(blocks.data(),blocks.size(),mip.data(),mip.size(),5,3,false));
    for(unsigned y=0;y<3;++y) for(unsigned x=0;x<5;++x) assert(mip[y*5+x]==(x<4?12:34));
    assert(!DecodeMip(blocks.data(),15,mip.data(),mip.size(),5,3,false));
    assert(!DecodeMip(blocks.data(),16,mip.data(),14,5,3,false));
    assert(!DecodeMip(blocks.data(),16,mip.data(),15,0,3,false));
}
