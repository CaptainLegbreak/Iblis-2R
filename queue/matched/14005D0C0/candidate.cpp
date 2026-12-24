typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
void* sub_0000000140B3AF40(const char* pszFormat, va_list args);   // 0x0000000140B3AF40

// 0x000000014005D0C0
void* sub_000000014005D0C0(const char* pszFormat, ...)
{
    va_list args;
    __va_start(&args, pszFormat);
    return sub_0000000140B3AF40(pszFormat, args);
}
