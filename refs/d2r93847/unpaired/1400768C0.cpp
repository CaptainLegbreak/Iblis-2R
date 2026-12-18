// A fixed-size buffer's formatted print: the buffer's size (0x40) is passed on with the variadic arguments.
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) __va_start(&ap, x)

int sub_000000014123E320(char* szDest, unsigned long long nMaxCount, const char* szFormat, va_list args);   // 0x000000014123E320

// 0x00000001400768C0
int sub_00000001400768C0(char* szBuffer, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    return sub_000000014123E320(szBuffer, 0x40, szFormat, args);
}
