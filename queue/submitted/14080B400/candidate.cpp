typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);

// 0x00000001407E7F60
int sub_00000001407E7F60(char* pBuffer, unsigned long long nSize, unsigned long long nCount, const char* pszFormat, void* pLocale, va_list args);

// 0x000000014080B400
unsigned int sub_000000014080B400(char* pBuffer, const char* pszFormat, ...)
{
    va_list args;
    __va_start(&args, pszFormat);
    unsigned int nWritten = sub_00000001407E7F60(pBuffer, 0xC, static_cast<unsigned long long>(-1), pszFormat, nullptr, args);
    pBuffer[0xC - 1] = 0;
    return nWritten > 0xC - 1 ? 0xC - 1 : nWritten;
}
