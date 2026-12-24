// Variadic front end: passes the format and the variable argument list to sub_0000000140B1C800.
typedef char* va_list_140B1C8A0;
extern "C" void __cdecl __va_start(va_list_140B1C8A0*, ...);
#pragma intrinsic(__va_start)

int sub_0000000140B1C800(const char* szFormat, va_list_140B1C8A0 args);   // 0x0000000140B1C800

// 0x0000000140B1C8A0
int sub_0000000140B1C8A0(const char* szFormat, ...)
{
    va_list_140B1C8A0 args;
    __va_start(&args, szFormat);
    return sub_0000000140B1C800(szFormat, args);
}
