typedef char* va_list;
#define va_start(ap, x) ((void)(__va_start(&ap, x)))
extern "C" void __cdecl __va_start(va_list*, ...);

int sub_0000000140BD2030(char* szBuffer, unsigned __int64 nSize, const char* szFormat, va_list args);   // 0x0000000140BD2030

// 0x0000000140BD20D0
int sub_0000000140BD20D0(char* szBuffer, unsigned __int64 nSize, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    return sub_0000000140BD2030(szBuffer, nSize, szFormat, args);
}
