// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#pragma once
#include <cstdint>
#include <numbers>

// Private building blocks for the compact annual model. No host calendar,
// locale, time zone, external maths library or mutable cache is required.
namespace sky {
using Time = std::int64_t;
inline constexpr Time second = 1'000'000;
inline constexpr Time day = 86'400 * second;
inline constexpr double pi = std::numbers::pi;
struct Utc { Time days, phase; };
struct Date { unsigned index, length; }; // January 1 = 0

[[nodiscard]] constexpr Utc split(Time t) noexcept
{
    const auto r = t % day;
    return {t / day - (r < 0), r < 0 ? r + day : r};
}

// Day zero of each Gregorian 400-year cycle starts a sequence of three
// short centuries. Only the final century ends in a leap year.
[[nodiscard]] constexpr Date date(Time days) noexcept
{
    const auto r = (days + 719'162) % 146'097;
    const auto cycle = static_cast<unsigned>(r < 0 ? r + 146'097 : r);
    const auto century = cycle == 146'096 ? 3U : cycle / 36'524;
    const auto within = cycle - century * 36'524;
    const auto year4 = within % 1461;
    const auto year = year4 == 1460 ? 3U : year4 / 365;
    const bool leap = year == 3 && (within / 1461 < 24 || century == 3);
    return {year4 - 365 * year, leap ? 366U : 365U};
}

struct Pair { double sine, cosine; };

// Quarter turns. Arguments are in [-1,4]. Reduction keeps |x| <= pi/4.
// Alternating sine and cosine expansions through degrees 17 and 16.
// The next terms have magnitude below 3e-18 before rounding.
[[nodiscard]] constexpr Pair direction(double q) noexcept
{
    const int quadrant = static_cast<int>(q + (q < 0 ? -0.5 : 0.5));
    const double x = (q - quadrant) * (pi / 2);
    const double z = x * x;
    const double s = x * (1 + z * (-1.0/6 + z * (1.0/120 + z * (-1.0/5040 +
        z * (1.0/362880 + z * (-1.0/39916800 + z * (1.0/6227020800 +
        z * (-1.0/1307674368000 + z / 355687428096000.0))))))));
    const double c = 1 + z * (-1.0/2 + z * (1.0/24 + z * (-1.0/720 +
        z * (1.0/40320 + z * (-1.0/3628800 + z * (1.0/479001600 +
        z * (-1.0/87178291200 + z / 20922789888000.0)))))));
    switch (quadrant) {
        case 1: return {c,-s};
        case 2: return {-s,-c};
        case -1: case 3: return {-c,s};
        default: return {s,c};
    }
}

[[nodiscard]] constexpr Pair twice(Pair p) noexcept
{
    return {2 * p.sine * p.cosine, (p.cosine - p.sine) * (p.cosine + p.sine)};
}

[[nodiscard]] constexpr double equation_minutes(Pair p, Pair p2) noexcept
{
    return 229.18 * (0.000075 + 0.001868*p.cosine - 0.032077*p.sine
                   - 0.014615*p2.cosine - 0.040849*p2.sine);
}

static_assert(split(-1).phase == day - 1 && split(-1).days == -1);
static_assert(date(0).index == 0 && date(0).length == 365);
static_assert(date(-25567).length == 365 && date(10957).length == 366);
} // namespace sky

namespace sky {
// acos(x) via the half-angle identity. Take the acute angle first.
// For tan(theta/2) above tan(pi/8), subtract pi/4 before evaluation.
// The final atan argument is at most 0.414214 in magnitude.
[[nodiscard]] inline double hour_angle(double x) noexcept
{
    const double u = x < 0 ? -x : x;
    const double t = __builtin_sqrt((1 - u) / (1 + u));
    const bool reduce = t > 0.41421356237309505;
    const double v = reduce ? (t - 1) / (t + 1) : t;
    const double square = v*v;
    double series = 1.0/45;
    for (int k = 43; k >= 1; k -= 2) series = 1.0/k - square*series;
    const double angle = 2 * ((reduce ? pi/4 : 0) + v*series);
    return x < 0 ? pi - angle : angle;
}


// Evaluate the compact annual model independently of any timezone.
// fraction is measured in days from UTC midnight.
struct Sun { double equation, declination; };
constexpr Sun sun(Time days, double fraction) noexcept
{
    const auto y = date(days);
    const auto p = direction(4*(y.index+(fraction-.5))/y.length);
    const auto q = twice(p);
    const auto c3 = q.cosine*p.cosine - q.sine*p.sine;
    const auto s3 = q.sine*p.cosine + q.cosine*p.sine;
    return {equation_minutes(p,q),
            0.006918 - 0.399912*p.cosine + 0.070257*p.sine
            - 0.006758*q.cosine + 0.000907*q.sine - 0.002697*c3 + 0.001480*s3};
}

struct Horizon {
    Pair site;
    explicit constexpr Horizon(double lat) noexcept : site(direction(lat/90)) {}

    // A value outside [-1,1] explicitly means that a crossing is absent.
    constexpr double cosine(double declination) const noexcept
    {
        constexpr double altitude = -direction(0.833/90).sine;
        const Pair dec = direction(declination * (2/pi));
        const double denom = site.cosine*dec.cosine;
        const double num = altitude-site.sine*dec.sine;
        return denom < 1e-12 ? (num<0 ? -2 : 2) : num/denom;
    }
};
} // namespace sky
