extern unsigned long long _Strftime_l(char*, unsigned long long, const char*, const void*, void*, void*); // 0x000000014158A92C
// 0x000000014158AA90
unsigned long long strftime(char* s, unsigned long long max, const char* fmt, const void* tm)
{
    return _Strftime_l(s, max, fmt, tm, nullptr, nullptr);
}
