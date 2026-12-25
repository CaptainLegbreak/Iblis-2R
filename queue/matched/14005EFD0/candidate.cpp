// Formats into a 64-character buffer.

typedef unsigned __int64 size_t;
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list* pArgs, ...);
#define va_start(ap, x) ((void)(__va_start(&ap, x)))

typedef char* sub_0000000140B57380_Args;
long long sub_0000000140B57380(char* pBuffer, unsigned long long nCount, const char* pFormat, sub_0000000140B57380_Args args);   // 0x0000000140B57380

// 0x000000014005EFD0
void sub_000000014005EFD0(char* szBuffer, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    sub_0000000140B57380(szBuffer, 0x40, szFormat, args);
}
