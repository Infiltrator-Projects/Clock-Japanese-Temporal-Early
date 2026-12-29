// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#include "clock.hpp"
#include <infiltratr/temporal_clock_resource.h>

namespace {
using API = InfiltratrTemporalClockProvider;
using Meta = InfiltratrTemporalResourceMetadata;
using dial::Time;
constexpr char id[] = "japanese-temporal-early";

bool render(const API *self, const char *locale, Time t, std::int32_t offset,
            bool fine, bool vertical, double lat, double lon,
            char *output, std::size_t capacity, std::size_t *length) noexcept
{
    const dial::Input input{t,offset,fine,lat,lon};
    if (!self || !output || !capacity || !dial::valid(input)) return false;
    const auto value = dial::read(input);
    // Measure UTF-8 bytes before touching either caller-owned output.
    // The second pass has no fallible operations or mutable external state.
    dial::Text counter{nullptr};
    dial::write(counter, value, vertical, locale);
    if (!counter.size || counter.size >= capacity) return false;
    dial::Text dest{output};
    dial::write(dest, value, vertical, locale);
    output[dest.size] = '\0';
    if (length) *length = dest.size;
    return true;
}

bool tick(const API *self, Time t, std::int32_t offset, bool fine, double lat,
          double lon, std::uint32_t *ms) noexcept
{
    const dial::Input input{t,offset,fine,lat,lon};
    if (!self || !ms || !dial::valid(input)) return false;
    const auto delay = dial::next(input);
    if (!delay) return false;
    *ms = delay;
    return true;
}

constexpr Meta metadata{
    .struct_size=sizeof(Meta), .abi_version=INFILTRATR_TEMPORAL_RESOURCE_METADATA_ABI,
    .kind=INFILTRATR_TEMPORAL_RESOURCE_CLOCK, .id=id, .name="Early Edo Japanese Temporal Clock",
    .supports_seconds=false, .requires_latitude=true, .requires_longitude=true
};
constexpr API provider{
    .struct_size=sizeof(API), .abi_version=INFILTRATR_TEMPORAL_CLOCK_PROVIDER_ABI,
    .clock_id=id, .format=render, .next_tick=tick
};
} // namespace

extern "C" [[gnu::visibility("default")]]
const Meta *infiltratr_temporal_resource_metadata_v1() noexcept { return &metadata; }

extern "C" [[gnu::visibility("default")]]
const API *infiltratr_temporal_clock_provider_v1() noexcept { return &provider; }

// Keep compiler stack checks in the freestanding module. No unwind or
// C runtime is available at this boundary. The symbol stays private.
#if defined(__SSP_STRONG__) && !__STDC_HOSTED__
extern "C" [[gnu::visibility("hidden"), gnu::used, noreturn]]
void __stack_chk_fail() noexcept { __builtin_trap(); }
#endif
