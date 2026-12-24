typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);

// 0x0000000140776E40
int sub_0000000140776E40(char* pBuffer, unsigned long long nSize, unsigned long long nCount, const char* pszFormat, void* pLocale, va_list args);

// 0x0000000140781DC0
unsigned int sub_0000000140781DC0(char* pBuffer, const char* pszFormat, ...)
{
    va_list args;
    __va_start(&args, pszFormat);
    unsigned int nWritten = sub_0000000140776E40(pBuffer, 0x30, static_cast<unsigned long long>(-1), pszFormat, nullptr, args);
    pBuffer[0x30 - 1] = 0;
    return nWritten > 0x30 - 1 ? 0x30 - 1 : nWritten;
}
