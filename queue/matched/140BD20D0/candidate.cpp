typedef char* va_list;
#define va_start(ap, x) ((void)(__va_start(&ap, x)))
extern "C" void __cdecl __va_start(va_list*, ...);

typedef char* sub_0000000140BD2030_Args;
long long sub_0000000140BD2030(char* pBuffer, unsigned long long nCount, const char* pFormat, sub_0000000140BD2030_Args args);   // 0x0000000140BD2030

// 0x0000000140BD20D0
int sub_0000000140BD20D0(char* szBuffer, unsigned __int64 nSize, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    return sub_0000000140BD2030(szBuffer, nSize, szFormat, args);
}
