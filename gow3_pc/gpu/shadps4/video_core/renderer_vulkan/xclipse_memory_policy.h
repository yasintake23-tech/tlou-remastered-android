// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include <cstdint>
#include <cstddef>
#include <cstdlib>
#include <cstdio>
#ifdef __ANDROID__
#include <sys/resource.h>
#endif
namespace Vulkan::XclipseMemory {
constexpr std::uint64_t MiB=1024ULL*1024;
inline bool Enabled() {
#ifdef __ANDROID__
    static const bool enabled=[] {const char* s=std::getenv("GOW3_XCLIPSE_LOW_RAM");return s && s[0]=='1';}();
    return enabled;
#else
    return false;
#endif
}
struct Sample { std::uint64_t available=0, rss=0; bool valid=false; std::uint64_t swap=0, major_faults=0; std::uint64_t rss_anon=0, rss_file=0, rss_shmem=0; };
inline Sample Read() {
    Sample s{};
#ifdef __ANDROID__
    if (auto* f=std::fopen("/proc/meminfo","r")) {
        char line[256];
        while (std::fgets(line,sizeof(line),f)) {
            unsigned long long kb=0;
            if (std::sscanf(line,"MemAvailable: %llu kB",&kb)==1) {
                s.available=kb*1024ULL; s.valid=true; break;
            }
        }
        std::fclose(f);
    }
    if (auto* f=std::fopen("/proc/self/status","r")) {
        char line[256];
        while (std::fgets(line,sizeof(line),f)) {
            unsigned long long kb=0;
            if (std::sscanf(line,"VmRSS: %llu kB",&kb)==1) s.rss=kb*1024ULL;
            if (std::sscanf(line,"VmSwap: %llu kB",&kb)==1) s.swap=kb*1024ULL;
            if (std::sscanf(line,"RssAnon: %llu kB",&kb)==1) s.rss_anon=kb*1024ULL;
            if (std::sscanf(line,"RssFile: %llu kB",&kb)==1) s.rss_file=kb*1024ULL;
            if (std::sscanf(line,"RssShmem: %llu kB",&kb)==1) s.rss_shmem=kb*1024ULL;
        }
        std::fclose(f);
    }
    struct rusage usage{};
    if (getrusage(RUSAGE_SELF,&usage)==0) s.major_faults=usage.ru_majflt;
#endif
    return s;
}
enum class Level { Normal, Pressure, Critical };
// A conservative secondary hint, never grounds for evicting live guest data.
constexpr bool PagingPressure(Sample s,std::uint64_t faults_per_sec) {
    return s.valid && s.swap>=512*MiB && s.available<1536*MiB && faults_per_sec>=1000;
}
// Android killed the process despite every V5 sample staying above 384 MiB.
constexpr bool CriticalPhysical(Sample s) {
    return s.valid && s.available<640*MiB;
}
constexpr Level Classify(std::uint64_t images, Sample s) {
    if (images>=1024*MiB || CriticalPhysical(s)) return Level::Critical;
    if (images>=768*MiB || (s.valid && s.available<896*MiB)) return Level::Pressure;
    return Level::Normal;
}
constexpr std::size_t IdleChunks=64, WarmupPipelines=384, PipelineTarget=1536, PipelinePressureTarget=1200;
constexpr std::size_t PipelineCriticalTarget=768;
constexpr std::size_t PipelineLimit(Sample s) {
    if (CriticalPhysical(s)) return PipelineCriticalTarget;
    if (s.valid && s.available<768*MiB) return PipelinePressureTarget;
    return PipelineTarget;
}
constexpr std::size_t PipelineBatch(Sample s) {
    return CriticalPhysical(s) ? 64 : 16;
}
constexpr bool OldPipeline(std::uint64_t now,std::uint64_t last, Sample s={}) {
    const auto age=CriticalPhysical(s) ? 256ULL : 1024ULL;
    return now>last && now-last>=age;
}
constexpr std::uint64_t TextureAge(Level level) {
    return level==Level::Critical ? 48 : 384;
}
constexpr std::size_t TextureBatch(Level level) {
    return level==Level::Critical ? 64 : 12;
}
constexpr bool AppendSlice(std::uint64_t& size,std::uint64_t bytes,
                           std::uint64_t alignment,std::uint64_t& offset) {
    constexpr std::uint64_t cap=16*MiB;
    if (!alignment || !bytes || size>cap) return false;
    const auto pad=(alignment-size%alignment)%alignment;
    if (pad>cap-size || bytes>cap-size-pad) return false;
    offset=size+pad;
    size=offset+bytes;
    return true;
}
} // namespace Vulkan::XclipseMemory
