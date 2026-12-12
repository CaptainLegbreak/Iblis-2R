typedef char* va_list;
#define va_start(ap, x) ((void)(__va_start(&ap, x)))
extern "C" void __cdecl __va_start(va_list*, ...);

int sub_00000001400E7CD0(char* szBuffer, unsigned __int64 nSize, unsigned __int64 nCount, const char* szFormat, va_list args);   // 0x00000001400E7CD0

// 0x0000000140809040
int sub_0000000140809040(char* szBuffer, unsigned __int64 nSize, unsigned __int64 nCount, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    return sub_00000001400E7CD0(szBuffer, nSize, nCount, szFormat, args);
}
