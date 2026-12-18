// From Iblis-Codex's SStrPrintf (Source/Storm/SOURCE/SSTR.CPP, 1.14d 0x00413A40). D2R asserts
// instead of validating, and checks that the length fits the int it returns.
#include "D2Assert.h"

// what <stdarg.h> gives (the build has no system headers): the compiler's own va_start
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) ((void)(__va_start(&ap, x)))
#define va_end(ap) ((void)(ap = (va_list)0))

unsigned long long InternalVPrintf(char* szDest, unsigned long long nMaxCount, const char* szFormat, va_list args);   // 0x000000014123D8F0

// 0x000000014123E050
int SStrPrintf(char* szDest, unsigned long long nMaxCount, const char* szFormat, ...)
{
#line 614 "Storm\\Storm\\src\\SStr.cpp"
    D2_ASSERT(szDest);
#line 615 "Storm\\Storm\\src\\SStr.cpp"
    D2_ASSERT(szFormat);

    va_list args;
    va_start(args, szFormat);
    const unsigned long long nResult = InternalVPrintf(szDest, nMaxCount, szFormat, args);
    va_end(args);
#line 624 "Storm\\Storm\\src\\SStr.cpp"
    D2_ASSERT(nResult <= 0x7FFFFFFF);
    return (int)nResult;
}
