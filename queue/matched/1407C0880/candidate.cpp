// Formats into a 20-character buffer.

typedef unsigned __int64 size_t;
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list* pArgs, ...);
#define va_start(ap, x) ((void)(__va_start(&ap, x)))

typedef char* sub_0000000140BD2030_Args;
long long sub_0000000140BD2030(char* pBuffer, unsigned long long nCount, const char* pFormat, sub_0000000140BD2030_Args args);   // 0x0000000140BD2030

// 0x00000001407C0880
void sub_00000001407C0880(char* szBuffer, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    sub_0000000140BD2030(szBuffer, 0x14, szFormat, args);
}
