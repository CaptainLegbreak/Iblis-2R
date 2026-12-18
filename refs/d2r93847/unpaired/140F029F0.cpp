// A fixed-size buffer's formatted print: the buffer's size (0x10) is passed on with the variadic arguments.
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) __va_start(&ap, x)

int sub_0000000141225D70(char* szBuffer, unsigned long long nBufferSize, const char* szFormat, va_list args);   // 0x0000000141225D70

// 0x0000000140F029F0
int sub_0000000140F029F0(char* szBuffer, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    return sub_0000000141225D70(szBuffer, 0x10, szFormat, args);
}
