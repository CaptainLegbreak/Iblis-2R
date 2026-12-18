// A fixed-size buffer's formatted print (0x100 bytes): the buffer's size is passed on with the variadic arguments;
// returns the buffer.
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) __va_start(&ap, x)

int sub_000000014122A5C0(char* szBuffer, unsigned long long nBufferSize, const char* szFormat, va_list args);   // 0x000000014122A5C0

// 0x000000014014FE00
char* sub_000000014014FE00(char* szBuffer, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    sub_000000014122A5C0(szBuffer, 0x100, szFormat, args);
    return szBuffer;
}
