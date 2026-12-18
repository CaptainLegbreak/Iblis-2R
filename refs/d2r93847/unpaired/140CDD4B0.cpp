// 0x0000000140CDD4B0  D2Client debug UI
// D2R debug UI (the Terror Zones debug panel and stat snapshot windows call it): a printf-style text call that
// forwards its format and arguments to the va_list form 0x140CDDA30 (ImGui's Text / TextV pattern).
// what <stdarg.h> gives (the build has no system headers): the compiler's own va_start
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) ((void)(__va_start(&ap, x)))

void sub_0000000140CDDA30_TextV(const char* szFormat, va_list args);   // 0x0000000140CDDA30

// 0x0000000140CDD4B0
void sub_0000000140CDD4B0_Text(const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    sub_0000000140CDDA30_TextV(szFormat, args);
}
