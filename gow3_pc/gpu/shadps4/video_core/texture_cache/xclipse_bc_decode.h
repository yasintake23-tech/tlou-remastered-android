// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include <cstdint>
#include <cstddef>

namespace VideoCore::Xclipse {
// BC4/BC5 UNORM reference decoder. Input is one tightly packed, detiled block.
// Preserve channel order and clip partial blocks at mip edges in the caller.
inline void DecodeBC4(const std::uint8_t* src, std::uint8_t* dst) {
    unsigned palette[8] = {src[0], src[1]};
    if (palette[0] > palette[1]) {
        for (unsigned i = 1; i <= 6; ++i)
            palette[i+1] = ((7-i)*palette[0] + i*palette[1])/7;
    } else {
        for (unsigned i = 1; i <= 4; ++i)
            palette[i+1] = ((5-i)*palette[0] + i*palette[1])/5;
        palette[6] = 0;
        palette[7] = 255;
    }
    std::uint64_t indices = 0;
    for (unsigned i = 0; i < 6; ++i)
        indices |= std::uint64_t(src[2+i]) << (8*i);
    for (unsigned i = 0; i < 16; ++i)
        dst[i] = static_cast<std::uint8_t>(palette[(indices >> (3*i)) & 7]);
}
inline void DecodeBC5(const std::uint8_t* src, std::uint8_t* dst) {
    std::uint8_t r[16], g[16];
    DecodeBC4(src, r);
    DecodeBC4(src+8, g);
    for (unsigned i = 0; i < 16; ++i) {
        dst[2*i] = r[i];
        dst[2*i+1] = g[i];
    }
}
// Decode one tightly packed linear 2D mip. The caller supplies validated
// source/destination capacities, separate nonoverlapping buffers, and pitch.
inline bool DecodeMip(const std::uint8_t* src, std::size_t src_size,
                      std::uint8_t* dst, std::size_t dst_size,
                      unsigned width, unsigned height, bool bc5) {
    if (!src || !dst || !width || !height) return false;
    const std::size_t channels = bc5 ? 2 : 1;
    const std::size_t bx = width/4 + (width%4 != 0);
    const std::size_t by = height/4 + (height%4 != 0);
    if (bx > src_size/(8*channels)/by ||
        std::size_t(width) > dst_size/channels/height) return false;
    for (std::size_t y = 0; y < by; ++y) {
        for (std::size_t x = 0; x < bx; ++x) {
            std::uint8_t block[32];
            const auto* input = src + (y*bx+x)*8*channels;
            if (bc5) DecodeBC5(input, block); else DecodeBC4(input, block);
            for (unsigned j = 0; j < 4 && y*4+j < height; ++j)
                for (unsigned i = 0; i < 4 && x*4+i < width; ++i)
                    for (std::size_t c = 0; c < channels; ++c)
                        dst[((y*4+j)*width+x*4+i)*channels+c] =
                            block[(j*4+i)*channels+c];
        }
    }
    return true;
}
} // namespace VideoCore::Xclipse
