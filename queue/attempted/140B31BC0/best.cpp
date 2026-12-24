typedef char* va_list;
#define va_start(ap, x) ((void)(__va_start(&ap, x)))
extern "C" void __cdecl __va_start(va_list*, ...);

int sub_0000000140B30FE0(void* pArg1, void* pArg2, void* pArg3, void* pArg4, va_list args);   // 0x0000000140B30FE0

// 0x0000000140B31BC0
int sub_0000000140B31BC0(void* pArg1, void* pArg2, void* pArg3, ...)
{
    va_list args;
    va_start(args, pArg3);
    return sub_0000000140B30FE0(pArg1, pArg2, pArg3, nullptr, args);
}
