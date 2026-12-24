// Variadic front end: forwards its first three arguments and the variable argument list to sub_0000000140B4C700.
typedef char* va_list_14005FAE0;
extern "C" void __cdecl __va_start(va_list_14005FAE0*, ...);
#pragma intrinsic(__va_start)

int sub_0000000140B4C700(char* szBuffer, unsigned long long nSize, const char* szFormat, void* pArgs);   // 0x0000000140B4C700

// 0x000000014005FAE0
int sub_000000014005FAE0(void* pFirst, void* pSecond, const char* szFormat, ...)
{
    va_list_14005FAE0 args;
    __va_start(&args, szFormat);
    return sub_0000000140B4C700((char*)pFirst, (unsigned long long)pSecond, szFormat, (void*)args);
}
