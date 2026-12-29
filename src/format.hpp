// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace dial {
using Time = std::int64_t;
using View = std::string_view;
inline constexpr Time second = 1'000'000;
inline constexpr Time day = 86'400 * second;
struct Input { Time us; std::int32_t offset; bool fine; double lat, lon; };

constexpr Time modulo(Time x, Time unit) noexcept
{
    const Time r = x % unit;
    return r < 0 ? r + unit : r;
}

constexpr Time floor_div(Time x, Time unit) noexcept
{
    return x / unit - (x % unit < 0);
}

constexpr std::uint32_t milliseconds(Time positive_us) noexcept
{
    return static_cast<std::uint32_t>((positive_us + 999) / 1000);
}

// Null storage measures exactly the same layout that the commit pass emits.
struct Text {
    char *data;
    std::size_t size = 0;

    void put(char c) noexcept
    {
        if (data) data[size] = c;
        ++size;
    }
    void append(View text) noexcept
    {
        if (data) for (std::size_t i=0; i<text.size(); ++i) data[size+i]=text[i];
        size += text.size();
    }
    void number(std::uint64_t n, unsigned width=1) noexcept
    {
        unsigned count = 1;
        for (auto q=n; q>=10; q/=10) ++count;
        if (count < width) count = width;
        size += count;
        if (data) for (unsigned i=1; i<=count; ++i) {
            data[size-i] = static_cast<char>('0' + n%10);
            n /= 10;
        }
    }
    void pair(unsigned n) noexcept
    {
        put(static_cast<char>('0'+n/10));
        put(static_cast<char>('0'+n%10));
    }
    void hms(unsigned seconds, bool fine, bool vertical) noexcept
    {
        const char sep = vertical ? '\n' : ':';
        pair(seconds/3600);
        put(sep);
        pair(seconds/60%60);
        if (fine) { put(sep); pair(seconds%60); }
    }
    void suffix(View label, bool vertical) noexcept
    {
        put(vertical ? '\n' : ' ');
        append(label);
    }
};
static_assert(floor_div(-1,second)==-1 && modulo(-1,day)==day-1);
} // namespace dial
