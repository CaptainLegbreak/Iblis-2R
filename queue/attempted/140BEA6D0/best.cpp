typedef char* va_list;
#define va_start(ap, x) ((void)(__va_start(&ap, x)))
extern "C" void __cdecl __va_start(va_list*, ...);

int sub_00000001407E7F60(void* pArg1, void* pArg2, void* pArg3, const char* szFormat, void* pArg5, va_list args);   // 0x00000001407E7F60

// 0x0000000140BEA6D0
int sub_0000000140BEA6D0(void* pArg1, void* pArg2, void* pArg3, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    void* pUnset;
    return sub_00000001407E7F60(pArg1, pArg2, pArg3, szFormat, pUnset, args);
}
