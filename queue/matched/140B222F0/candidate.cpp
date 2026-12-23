typedef char* va_list;
typedef unsigned long long size_t;
extern "C" void __cdecl __va_start(va_list*, ...);
typedef char* sub_0000000140BD2030_Args;
long long sub_0000000140BD2030(char* pBuffer, unsigned long long nCount, const char* pFormat, sub_0000000140BD2030_Args args);   // 0x0000000140BD2030

// 0x0000000140B222F0
int sub_0000000140B222F0(char* szBuffer, const char* szFormat, ...)
{
    va_list args;
    __va_start(&args, szFormat);
    return sub_0000000140BD2030(szBuffer, 0x104, szFormat, args);
}
