// SPDX-License-Identifier: GPL-3.0-or-later
#include <infiltratr/temporal_clock_resource.h>
#include <cstdint>
#include <cstdio>
#include <iterator>

extern "C" const InfiltratrTemporalClockProvider *infiltratr_temporal_clock_provider_v1() noexcept;
int main()
{
    const auto *p = infiltratr_temporal_clock_provider_v1();
    constexpr std::int64_t epochs[]{
        -3506716800000000LL, -86400000000LL, 0, 946728000000000LL,
        1704067200000000LL, 1735689600000000LL, 1735689599500000LL
    };
    constexpr double meridians[]{-180,-122.4,-73.99,0,15,77,145.4,180};
    std::uint64_t checksum{};
    char text[64]{};
    for (unsigned i = 0; i < 4096; ++i) {
        const auto us = epochs[i % std::size(epochs)] +
            (static_cast<std::int64_t>(i)-43200) * 1000003;
        const double lon = meridians[(i/4) % std::size(meridians)];
        std::size_t length{};
        std::uint32_t delay{};
        if (!p->format(p,(i&4)?"en_AU":nullptr,us,39600,i&1,i&2,-36.4,lon,text,sizeof text,&length)
            || !length || length >= sizeof text || text[length]
            || !p->next_tick(p,us,39600,i&1,-36.4,lon,&delay) || !delay)
            return 1;
        checksum += length + delay;
    }
    std::printf("PGO training passed 8192 calls, checksum %llu\n",
                static_cast<unsigned long long>(checksum));
}
