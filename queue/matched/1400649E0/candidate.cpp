// Variadic front end: forwards its first three arguments and the variable argument list to sub_0000000140BC6AA0.
typedef char* va_list_1400649E0;
extern "C" void __cdecl __va_start(va_list_1400649E0*, ...);
#pragma intrinsic(__va_start)

int sub_0000000140BC6AA0(char* szBuffer, unsigned long long nSize, const char* szFormat, void* pArgs);   // 0x0000000140BC6AA0

// 0x00000001400649E0
int sub_00000001400649E0(void* pFirst, void* pSecond, const char* szFormat, ...)
{
    va_list_1400649E0 args;
    __va_start(&args, szFormat);
    return sub_0000000140BC6AA0((char*)pFirst, (unsigned long long)pSecond, szFormat, (void*)args);
}
