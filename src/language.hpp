// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
namespace dial {
constexpr char lower(char c) noexcept
{
    return c >= 'A' && c <= 'Z' ? static_cast<char>(c + ('a'-'A')) : c;
}
constexpr bool end_tag(char c) noexcept
{
    return !c || c=='-' || c=='_' || c=='.' || c=='@';
}
constexpr bool language(const char *p, const char *tag) noexcept
{
    if (!p) return false;
    for (; *tag; ++tag,++p) if (lower(*p)!=*tag) return false;
    return end_tag(*p);
}
constexpr bool traditional(const char *p) noexcept
{
    if (!language(p,"zh")) return false;
    p+=2;
    while (*p=='-' || *p=='_') {
        ++p;
        if (language(p,"hans")) return false;
        if (language(p,"hant") || language(p,"tw") ||
            language(p,"hk") || language(p,"mo")) return true;
        while (!end_tag(*p)) ++p;
    }
    return false;
}
static_assert(language("ZH-TW","zh") && !language("jaunty","ja"));
} // namespace dial
