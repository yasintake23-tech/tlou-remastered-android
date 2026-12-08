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
    assert(Classify(0,{639*MiB,0,true})==Level::Critical);
    assert(Classify(0,{640*MiB,0,true})==Level::Pressure);
    assert(Classify(0,{895*MiB,0,true})==Level::Pressure);
    assert(Classify(0,{896*MiB,0,true})==Level::Normal);
    assert(!CriticalPhysical({0,0,false}));
    assert(Classify(0,{0,0,false})==Level::Normal);
    assert(IdleChunks*128*1024==8*MiB);
    assert(!OldPipeline(100,101) && !OldPipeline(1023,0) && OldPipeline(1024,0));
    assert(!OldPipeline(1000,744) && OldPipeline(1000,744,{383*MiB,0,true}));
    assert(PipelineLimit({})==1536 && PipelineLimit({700*MiB,0,true})==1200);
    assert(PipelineLimit({600*MiB,0,true})==768);
    assert(PipelineLimit({383*MiB,0,true})==768);
    assert(PipelineBatch({700*MiB,0,true})==16 && PipelineBatch({600*MiB,0,true})==64);
    assert(PagingPressure({1300*MiB,300*MiB,true,820*MiB},2000));
    assert(!PagingPressure({1300*MiB,300*MiB,true,820*MiB},100));
    assert(!PagingPressure({1700*MiB,300*MiB,true,820*MiB},2000));
    assert(!PagingPressure({1300*MiB,300*MiB,true,256*MiB},2000));
    assert(TextureAge(Level::Pressure)>TextureAge(Level::Critical));
    assert(TextureBatch(Level::Pressure)<TextureBatch(Level::Critical));
    std::uint64_t size=0,offset=0;
    assert(AppendSlice(size,13,16,offset) && offset==0 && size==13);
    assert(AppendSlice(size,5,16,offset) && offset==16 && size==21);
    assert(!AppendSlice(size,16*MiB,16,offset) && size==21);
    assert(!AppendSlice(size,1,0,offset));
    assert(!AppendSlice(size,0,16,offset));
}
