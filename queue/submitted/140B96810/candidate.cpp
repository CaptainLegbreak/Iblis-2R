// Variadic front end: passes the format and the variable argument list to sub_0000000140B96770.
typedef char* va_list_140B96810;
extern "C" void __cdecl __va_start(va_list_140B96810*, ...);
#pragma intrinsic(__va_start)

int sub_0000000140B96770(const char* szFormat, va_list_140B96810 args);   // 0x0000000140B96770

// 0x0000000140B96810
int sub_0000000140B96810(const char* szFormat, ...)
{
    va_list_140B96810 args;
    __va_start(&args, szFormat);
    return sub_0000000140B96770(szFormat, args);
}
