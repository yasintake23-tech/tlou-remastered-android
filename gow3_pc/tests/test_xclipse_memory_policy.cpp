// SPDX-License-Identifier: GPL-2.0-or-later
#include "../gpu/shadps4/video_core/renderer_vulkan/xclipse_memory_policy.h"
#include <cassert>
using namespace Vulkan::XclipseMemory;
int main() {
    assert(Classify(512*MiB,{})==Level::Normal);
    assert(Classify(768*MiB,{})==Level::Pressure);
    assert(Classify(1024*MiB,{})==Level::Critical);
    assert(Classify(0,{767*MiB,0,true})==Level::Pressure);
    assert(Classify(0,{383*MiB,0,true})==Level::Critical);
    assert(Classify(0,{0,0,false})==Level::Normal);
    assert(IdleChunks*128*1024==8*MiB);
    assert(!OldPipeline(100,101) && !OldPipeline(255,0) && OldPipeline(256,0));
    assert(!OldPipeline(1000,900) && OldPipeline(1000,744));
}
