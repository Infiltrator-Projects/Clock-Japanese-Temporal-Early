// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Test-only model. Deliberately does not include any provider header.
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <numbers>
#include <string>

namespace reference {
using namespace std::chrono;
using Time = std::int64_t;
constexpr Time S=1'000'000, D=86'400*S;
struct Case { Time t; int z; bool fine; double lat,lon; };
inline Time wrap(Time x,Time d) { return (x%d+d)%d; }
inline std::string digits(Time x,int width=2)
{
    const auto s=std::to_string(x);
    return std::string(s.size()<static_cast<unsigned>(width) ? width-s.size() : 0,'0')+s;
}
inline std::string hms(Time t,bool fine)
{
    return digits(t/3600)+":"+digits(t/60%60)+(fine?":"+digits(t%60):"");
}

constexpr long double pi = std::numbers::pi_v<long double>;
struct Sky { long double minutes,declination; };

// Calendar decomposition by chrono and long-double system trigonometry
// are independent of the freestanding provider's arithmetic.
inline Sky sky(Time t)
{
    const sys_time<microseconds> epoch{microseconds{t}};
    const auto date = floor<days>(epoch);
    const auto y = year_month_day{date}.year();
    const long double ordinal = (date-sys_days{y/January/1}).count();
    const long double g=2*pi*(ordinal+((epoch-date).count()/static_cast<long double>(D)-.5L))
                         /(y.is_leap()?366:365);
    return {229.18L*(.000075L+.001868L*std::cos(g)-.032077L*std::sin(g)
                   -.014615L*std::cos(2*g)-.040849L*std::sin(2*g)),
            .006918L-.399912L*std::cos(g)+.070257L*std::sin(g)
           -.006758L*std::cos(2*g)+.000907L*std::sin(2*g)
           -.002697L*std::cos(3*g)+.001480L*std::sin(3*g)};
}

inline long double angle(Sky s,double lat)
{
    const auto a = lat*pi/180;
    const auto denom = std::cos(a)*std::cos(s.declination);
    const auto elevation = std::sin(-(.833L)*pi/180);
    const auto num = elevation-std::sin(a)*std::sin(s.declination);
    return std::abs(denom)<1e-12L ? (num<0?-2:2) : num/denom;
}
inline std::string expected_label(Case x)
{
    const auto now=sky(x.t);
    const auto c=angle(now,x.lat);
    if (std::abs(c)>1) return "N/A 和時";
    const auto t=wrap(x.t,D)/1e6L+240.0L*x.lon+60*now.minutes;
    const auto phase=std::fmod(86400+t,86400.0L);
    const auto half=std::acos(c)*43200/pi + 2160;
    if (half<=0 || half>=43200) return "N/A 和時";
    const bool light=phase>=43200-half && phase<43200+half;
    const auto ratio=light?(phase-43200+half)/(2*half)
        : std::fmod(phase+43200-half,86400.0L)/(86400-2*half);
    const std::string slots[]{"U","Tatsu","Mi","Uma","Hitsuji","Saru","Tori","Inu","I","Ne","Ushi","Tora"};
    const std::string strikes[]{"六","五","四","九","八","七"};
    const int index=static_cast<int>(6*ratio);
    return slots[index+(light?0:6)]+" · "+strikes[index]+" bells";
}
} // namespace reference
