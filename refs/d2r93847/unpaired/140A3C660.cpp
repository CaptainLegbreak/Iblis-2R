// A fixed-size buffer's formatted print: the buffer's size (0x100) is passed on with the variadic arguments.
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) __va_start(&ap, x)

int sub_0000000140A3D3F0(char* szBuffer, unsigned long long nBufferSize, const char* szFormat, va_list args);   // 0x0000000140A3D3F0

// 0x0000000140A3C660
int sub_0000000140A3C660(char* szBuffer, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    return sub_0000000140A3D3F0(szBuffer, 0x100, szFormat, args);
}
