typedef char* va_list;
typedef unsigned long long size_t;
extern "C" void __cdecl __va_start(va_list*, ...);
int sub_0000000140BD2030(char* szBuffer, size_t nBufferSize, const char* szFormat, va_list pArgs);   // 0x0000000140BD2030

// 0x0000000140B222F0
int sub_0000000140B222F0(char* szBuffer, const char* szFormat, ...)
{
    va_list args;
    __va_start(&args, szFormat);
    return sub_0000000140BD2030(szBuffer, 0x104, szFormat, args);
}
