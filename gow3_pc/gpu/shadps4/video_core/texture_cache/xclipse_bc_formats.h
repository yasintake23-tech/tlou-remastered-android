// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include <cstdint>
#include <cstddef>
#include <cstring>
#define BCDECDEF static inline
#define BCDEC_IMPLEMENTATION
#include "xclipse_bcdec_vendor.h"
#undef BCDEC_IMPLEMENTATION
#undef BCDECDEF

namespace VideoCore::Xclipse {
enum class BC { Four, Five, SixSigned, SixUnsigned, Seven };
inline unsigned PixelBytes(BC f) {
    return f==BC::Four ? 1 : f==BC::Five ? 2 :
           (f==BC::SixSigned || f==BC::SixUnsigned) ? 8 : 4;
}
inline unsigned BlockBytes(BC f) { return f==BC::Four ? 8 : 16; }
// Decode a single slice of a detiled mip. No source padding is copied.
inline bool DecodeSlice(BC f, const std::uint8_t* src, std::size_t src_size,
                        unsigned pitch_blocks, unsigned width, unsigned height,
                        std::uint8_t* dst, std::size_t dst_size) {
    if(!src || !dst || !width || !height) return false;
    const std::size_t bx=width/4+(width%4!=0), by=height/4+(height%4!=0);
    const std::size_t b=BlockBytes(f), p=PixelBytes(f);
    if(pitch_blocks<bx || bx>src_size/b ||
       (by-1)>(src_size/b-bx)/pitch_blocks ||
       std::size_t(width)>dst_size/p/height) return false;
    for(std::size_t y=0;y<by;++y) for(std::size_t x=0;x<bx;++x) {
        alignas(8) std::uint8_t block[128]{};
        alignas(8) std::uint8_t compressed[16]{};
        std::memcpy(compressed,src+(y*pitch_blocks+x)*b,b);
        switch(f) {
        case BC::Four: bcdec_bc4(compressed,block,4); break;
        case BC::Five: bcdec_bc5(compressed,block,8); break;
        case BC::Seven: bcdec_bc7(compressed,block,16); break;
        default: {
            std::uint16_t rgb[48]{}, rgba[64]{};
            bcdec_bc6h_half(compressed,rgb,12,f==BC::SixSigned);
            for(unsigned i=0;i<16;++i) {
                for(unsigned j=0;j<3;++j) rgba[i*4+j]=rgb[i*3+j];
                rgba[i*4+3]=0x3c00;
            }
            std::memcpy(block,rgba,sizeof rgba);
            break;
        }}
        for(unsigned j=0;j<4 && y*4+j<height;++j) {
            const auto n=std::size_t(width)-x*4;
            std::memcpy(dst+((y*4+j)*width+x*4)*p,block+j*4*p,(n<4?n:4)*p);
        }
    }
    return true;
}
} // namespace VideoCore::Xclipse
