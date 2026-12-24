// Formats into a 32-byte buffer, always terminated, and returns the length written (at most 31).
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) ((void)(__va_start(&ap, x)))

int sub_0000000140776E40(char* pBuffer, unsigned long long nSize, unsigned long long nCount, const char* szFormat, void* pUnused, va_list pArgs);   // 0x0000000140776E40

// 0x0000000140F51A50
unsigned int sub_0000000140F51A50(char* pBuffer, const char* szFormat, ...)
{
    va_list pArgs;
    va_start(pArgs, szFormat);
    unsigned int nLength = sub_0000000140776E40(pBuffer, 32, (unsigned long long)-1, szFormat, nullptr, pArgs);
    pBuffer[31] = 0;
    return nLength > 31 ? 31 : nLength;
}
