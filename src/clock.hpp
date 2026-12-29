// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#pragma once
#include "format.hpp"
#include "language.hpp"
#include "solar.hpp"

namespace dial {

constexpr bool valid(Input x) noexcept
{
    return x.lat>=-90 && x.lat<=90 && x.lon>=-180 && x.lon<=180;
}
struct Reading {
    int value;
    bool daylight;
    friend constexpr bool operator==(Reading,Reading) = default;
};
inline constexpr Reading missing{-1,false};

// Compare numerical periods directly. Translation and layout cannot
// move an astronomical boundary or affect the next timer.
inline Reading sample(Input x, const sky::Horizon &site) noexcept
{
    const auto utc = sky::split(x.us);
    const auto model = sky::sun(utc.days,static_cast<double>(utc.phase)/day);
    const auto h = site.cosine(model.declination);
    if (h < -1 || h > 1) return missing;
    const auto raw = utc.phase/static_cast<long double>(second)
        + static_cast<long double>(x.lon)*240 + model.equation*60.0L;
    const auto apparent = raw<0 ? raw+86400 : raw>=86400 ? raw-86400 : raw;
    const double half = sky::hour_angle(h)*(43200/sky::pi) + 2160;
    if (half<=0 || half>=43200) return missing;
    const auto dawn = 43200-half, dusk = 43200+half;
    const bool daylight = apparent>=dawn && apparent<dusk;
    const auto span = daylight ? 2*half : 86400-2*half;
    const auto elapsed = daylight ? apparent-dawn
        : apparent>=dusk ? apparent-dusk : apparent+86400-dusk;
    const int count = 6;
    const int part = static_cast<int>(elapsed*count/span);
    const int slot = part<count ? part : count-1;
    return {slot,daylight};
}
inline Reading read(Input x) noexcept { return sample(x,sky::Horizon{x.lat}); }

inline std::uint32_t next(Input x) noexcept
{
    const sky::Horizon site{x.lat};
    const auto initial = sample(x,site);
    const bool polar = initial==missing;
    const unsigned horizon = polar ? 60000U : 86400000U;
    const auto limit = x.us > INT64_MAX-Time{1000}*horizon
        ? static_cast<unsigned>((INT64_MAX-x.us)/1000) : horizon;
    if (!limit) return 0;
    auto changed = [&](unsigned ms) {
        auto probe=x;
        probe.us+=ms*Time{1000};
        return sample(probe,site)!=initial;
    };
    // While unavailable, check the whole retry interval for a return.
    // On a transition bracket, find the first visible millisecond.
    unsigned lo=0;
    unsigned hi=polar ? 60000U : 30000U;
    for (;;) {
        if (hi>limit) hi=limit;
        if (changed(hi)) break;
        if (hi==limit) return polar && limit==60000U ? limit : 0;
        lo=hi;
        hi += hi<30000 ? hi : 60000;
    }
    while (hi-lo>1) {
        const auto mid=lo+(hi-lo)/2;
        if (changed(mid)) hi=mid;
        else lo=mid;
    }
    return hi;
}

inline void write(Text &out, Reading r, bool vertical, const char *locale) noexcept
{
    using namespace std::literals;
    if (r==missing) { out.append("N/A"); out.suffix("和時",vertical); return; }
    constexpr View romanised[]{"U","Tatsu","Mi","Uma","Hitsuji","Saru",
                               "Tori","Inu","I","Ne","Ushi","Tora"};
    constexpr View branch[]{"卯","辰","巳","午","未","申","酉","戌","亥","子","丑","寅"};
    constexpr View bells[]{"六","五","四","九","八","七"};
    const auto index = (r.daylight ? 0 : 6)+r.value;
    const auto divider = vertical ? "\n"sv : " · "sv;
    const bool jp = !locale || language(locale,"ja");
    const bool cn = language(locale,"zh");
    out.append(jp || cn ? branch[index] : romanised[index]);
    if (jp) out.append("の刻");
    if (cn) out.append("刻");
    out.append(divider);
    out.append(bells[r.value]);
    if (jp) out.append("つ");
    else if (cn) out.append(traditional(locale) ? "聲"sv : "声"sv);
    else if (language(locale,"ko")) out.append("타");
    else if (language(locale,"de")) out.append(" Schläge");
    else if (language(locale,"es")) out.append(" campanadas");
    else if (language(locale,"fr")) out.append(" coups");
    else if (language(locale,"it")) out.append(" rintocchi");
    else if (language(locale,"pt")) out.append(" badaladas");
    else if (language(locale,"ru")) out.append(" ударов");
    else out.append(" bells");
}
} // namespace dial
