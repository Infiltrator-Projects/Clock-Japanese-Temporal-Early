// SPDX-License-Identifier: GPL-3.0-or-later
// Compare two DSOs through the same Common wrapper, with the same instants.
// Each pair runs in alternating order to reduce bias from scheduling or heat.
#include <infiltratr/temporal_clock_resource.h>
#include <algorithm>
#include <array>
#include <ctime>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>

namespace {
// Exclude time waiting to be scheduled on a busy build host.
std::uint64_t cpu_ns()
{
    timespec t{};
    if (clock_gettime(CLOCK_THREAD_CPUTIME_ID,&t)!=0) std::abort();
    return static_cast<std::uint64_t>(t.tv_sec)*1000000000+t.tv_nsec;
}
using Module = InfiltratrTemporalClockModule;
using Owner = std::unique_ptr<Module, decltype(&infiltratr_temporal_clock_module_free)>;
struct Case { const char *name; bool fine; bool tick; };
constexpr std::array cases{
    Case{"format-coarse",false,false}, Case{"format-fine",true,false},
    Case{"timer-coarse",false,true}, Case{"timer-fine",true,true}};
constexpr unsigned repeats = 15;
constexpr unsigned calls = 1600;
constexpr auto start = INT64_C(1718400123123456);

void require(bool value)
{
    if (!value) {
        std::fputs("Benchmark requires matching, successful readings\n", stderr);
        std::exit(1);
    }
}

std::uint64_t batch(const Module *m, Case item, unsigned count)
{
    char buf[256]{};
    std::uint64_t sum{};
    for (unsigned i = 0; i < count; ++i) {
        auto us = start + i * INT64_C(17000003);
        if (item.tick) {
            std::uint32_t delay{};
            require(infiltratr_temporal_clock_next_tick(m,us,39600,item.fine,-36.4,145.4,&delay));
            sum += delay;
        } else {
            std::size_t n{};
            require(infiltratr_temporal_clock_format(m,"en_AU",us,39600,item.fine,i&1,-36.4,145.4,
                                                      buf,sizeof buf,&n));
            require(n && n < sizeof buf && !buf[n]);
            sum += n + static_cast<unsigned char>(buf[0]) + static_cast<unsigned char>(buf[n-1]);
        }
    }
    return sum;
}
}

int main(int argc, char **argv)
{
    if (argc != 3) return 2;
    const Owner a(infiltratr_temporal_clock_module_open(argv[1]),infiltratr_temporal_clock_module_free);
    const Owner b(infiltratr_temporal_clock_module_open(argv[2]),infiltratr_temporal_clock_module_free);
    require(a && b);
    for (auto m : {a.get(), b.get()})
        require(std::strcmp(infiltratr_temporal_clock_module_metadata(m)->id,"japanese-temporal-early") == 0);
    std::puts("case,base_ns,new_ns,speedup,base_min,base_max,new_min,new_max");
    for (Case item : cases) {
        require(batch(a.get(),item,10000) == batch(b.get(),item,10000));
        std::array<double,repeats> samples[2]{};
        for (unsigned r = 0; r < repeats; ++r) {
            std::uint64_t sums[2]{};
            for (unsigned j = 0; j < 2; ++j) {
                const unsigned i = (r+j)%2;
                const auto begin = cpu_ns();
                sums[i] = batch(i ? b.get() : a.get(),item,calls);
                const auto dt = cpu_ns() - begin;
                samples[i][r] = static_cast<double>(dt) / calls;
            }
            require(sums[0] == sums[1]);
        }
        for (auto &series : samples) std::sort(series.begin(),series.end());
        const auto x = samples[0][repeats/2], y = samples[1][repeats/2];
        std::printf("%s,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f\n",item.name,x,y,x/y,
                    samples[0].front(),samples[0].back(),samples[1].front(),samples[1].back());
    }
}
