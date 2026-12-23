// iblis: std:c++17
#define _SILENCE_CXX17_CODECVT_HEADER_DEPRECATION_WARNING
#include <codecvt>

// std::codecvt_utf8_utf16<wchar_t>::do_in: the toolset's own template, instantiated here.
// 0x000000014132E2F0
template std::codecvt_utf8_utf16<wchar_t>::result std::codecvt_utf8_utf16<wchar_t>::do_in(std::mbstate_t&, const char*, const char*, const char*&, wchar_t*, wchar_t*, wchar_t*&) const;
