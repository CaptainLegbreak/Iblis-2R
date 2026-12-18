// D2R-only: variadic wrapper; returns 27 when the callee reports a failure. Written from the disassembly.

// what <stdarg.h> gives (the build has no system headers): the compiler's own va_start
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) ((void)(__va_start(&ap, x)))

int sub_00000001411E2050(void* pTarget, const char* szFormat, va_list args);   // 0x00000001411E2050

// 0x00000001411D3550
int sub_00000001411D3550(void* pTarget, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    return sub_00000001411E2050(pTarget, szFormat, args) ? 27 : 0;
}
