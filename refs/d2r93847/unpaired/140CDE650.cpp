typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) __va_start(&ap, x)

int sub_0000000140CDE730(char* szBuffer, unsigned long long nBufferSize, const char* szFormat, va_list args);   // 0x0000000140CDE730

// 0x0000000140CDE650
int sub_0000000140CDE650(char* szDest, unsigned long long nCount, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    return sub_0000000140CDE730(szDest, nCount, szFormat, args);
}
