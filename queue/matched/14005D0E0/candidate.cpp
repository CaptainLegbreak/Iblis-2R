typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
void* sub_0000000140BB4EB0(const char* pszFormat, va_list args);   // 0x0000000140BB4EB0

// 0x000000014005D0E0
void* sub_000000014005D0E0(const char* pszFormat, ...)
{
    va_list args;
    __va_start(&args, pszFormat);
    return sub_0000000140BB4EB0(pszFormat, args);
}
