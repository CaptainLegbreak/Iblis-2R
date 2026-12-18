// iblis: std:c++17
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) __va_start(&ap, x)

void* sub_0000000140CDE730(void* pTarget, void* pArg, const char* szFormat, va_list args);   // 0x0000000140CDE730
// iblis: differs this unit's calls need this shape (bytes equal with it; found by the C++ standard sweep)

// 0x0000000140CDDBC0
void* sub_0000000140CDDBC0(void* pTarget, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    return sub_0000000140CDE730(pTarget, nullptr, szFormat, args);
}
