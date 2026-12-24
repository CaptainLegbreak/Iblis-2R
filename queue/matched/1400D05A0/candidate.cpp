// Variadic front end: forwards its first three arguments and the variable argument list to sub_0000000140B474D0.
typedef char* va_list_1400D05A0;
extern "C" void __cdecl __va_start(va_list_1400D05A0*, ...);
#pragma intrinsic(__va_start)

int sub_0000000140B474D0(char* pBuffer, unsigned long long nSize, const char* pFormat, void* pArgs);   // 0x0000000140B474D0

// 0x00000001400D05A0
int sub_00000001400D05A0(void* pFirst, void* pSecond, const char* szFormat, ...)
{
    va_list_1400D05A0 args;
    __va_start(&args, szFormat);
    return sub_0000000140B474D0((char*)pFirst, (unsigned long long)pSecond, szFormat, (void*)args);
}
