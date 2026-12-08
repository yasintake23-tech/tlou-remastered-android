// SPDX-License-Identifier: GPL-2.0-or-later
#include "../gpu/shadps4/video_core/texture_cache/xclipse_bc_formats.h"
#include <array>
#include <cassert>
using namespace VideoCore::Xclipse;
int main() {
    std::array<std::uint8_t,32> blocks{17,0,0,0,0,0,0,0,29,0};
    std::array<std::uint8_t,128> out{};
    assert(DecodeSlice(BC::Four,blocks.data(),16,2,5,3,out.data(),15));
    for(unsigned y=0;y<3;++y) for(unsigned x=0;x<5;++x) assert(out[y*5+x]==(x<4?17:29));
    assert(!DecodeSlice(BC::Four,blocks.data(),15,2,5,3,out.data(),15));
    assert(!DecodeSlice(BC::Four,blocks.data(),16,1,5,3,out.data(),15));
    assert(!DecodeSlice(BC::Four,blocks.data(),16,2,5,3,out.data(),14));
    assert(DecodeSlice(BC::Five,blocks.data(),16,1,4,4,out.data(),32));
    for(unsigned i=0;i<16;++i) {assert(out[2*i]==17);assert(out[2*i+1]==29);}
    blocks.fill(0);
    assert(DecodeSlice(BC::Seven,blocks.data(),16,1,4,4,out.data(),64));
    for(unsigned i=0;i<64;++i) assert(out[i]==0);
    assert(DecodeSlice(BC::SixSigned,blocks.data(),16,1,4,4,out.data(),128));
    for(unsigned i=0;i<16;++i) {assert(out[i*8+6]==0);assert(out[i*8+7]==0x3c);}
    assert(DecodeSlice(BC::SixUnsigned,blocks.data(),16,1,4,4,out.data(),128));
}
