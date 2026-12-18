// A fixed-size buffer's formatted print: the buffer's size (0x12c) is passed on with the variadic arguments.
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) __va_start(&ap, x)

int sub_000000014122A670(char* szBuffer, unsigned long long nBufferSize, const char* szFormat, va_list args);   // 0x000000014122A670

// 0x000000014016B760
int sub_000000014016B760(char* szBuffer, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    return sub_000000014122A670(szBuffer, 0x12c, szFormat, args);
}
