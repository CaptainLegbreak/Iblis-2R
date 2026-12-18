// A global's dynamic initializer, written as a plain function: the "C" locale, created once.

typedef struct __crt_locale_pointers* _locale_t;
extern "C" _locale_t __cdecl _create_locale(int nCategory, const char* szLocale);   // 0x00000001412EF98C
extern _locale_t g_00000001434CF038;   // 0x00000001434CF038

// 0x000000014004BA60
void sub_000000014004BA60()
{
    g_00000001434CF038 = _create_locale(0, "C");
}
