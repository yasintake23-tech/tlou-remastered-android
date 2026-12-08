// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include <cstdint>
#include <cstddef>
#include <cstdlib>
#include <cstdio>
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
struct Sample { std::uint64_t available=0, rss=0; bool valid=false; };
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
            if (std::sscanf(line,"VmRSS: %llu kB",&kb)==1) { s.rss=kb*1024ULL; break; }
        }
        std::fclose(f);
    }
#endif
    return s;
}
enum class Level { Normal, Pressure, Critical };
constexpr Level Classify(std::uint64_t images, Sample s) {
    if (images>=1024*MiB || (s.valid && s.available<384*MiB)) return Level::Critical;
    if (images>=768*MiB || (s.valid && s.available<768*MiB)) return Level::Pressure;
    return Level::Normal;
}
constexpr std::size_t IdleChunks=64, WarmupPipelines=256, PipelineTarget=1200, PipelinePressureTarget=768;
constexpr bool OldPipeline(std::uint64_t now,std::uint64_t last) {
    return now>last && now-last>=256;
}
} // namespace Vulkan::XclipseMemory
