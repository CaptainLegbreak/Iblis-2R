typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
int sub_0000000140AB0CB0(void* pTarget, const char* pszFormat, va_list args);   // 0x0000000140AB0CB0

// 0x0000000140AB0F90
int sub_0000000140AB0F90(void* pTarget, const char* pszFormat, ...)
{
    va_list args;
    __va_start(&args, pszFormat);
    return sub_0000000140AB0CB0(pTarget, pszFormat, args);
}
