typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) __va_start(&ap, x)

int sub_0000000141311DF0(void* pArg1, void* pArg2, void* pArg3, const char* szFormat, int nMode, va_list args);   // 0x0000000141311DF0

// 0x0000000141311DC0
int sub_0000000141311DC0(void* pArg1, void* pArg2, void* pArg3, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    return sub_0000000141311DF0(pArg1, pArg2, pArg3, szFormat, 1, args);
}
