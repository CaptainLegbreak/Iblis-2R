typedef char* va_list;
extern "C" void __cdecl __va_start(va_list* pArgs, ...);
#pragma intrinsic(__va_start)

int sub_00000001407E7F60(char* pBuffer, unsigned long long nBufferSize, unsigned long long nMaxCount, const char* szFormat, void* pUnused, va_list pArgs);   // 0x00000001407E7F60

struct ShortText_14080B450
{
    char szText[0x80];         // 0x00
};

// 0x000000014080B450
unsigned int sub_000000014080B450(ShortText_14080B450* pText, const char* szFormat, ...)
{
    va_list pArgs;
    __va_start(&pArgs, szFormat);
    unsigned int nWritten = sub_00000001407E7F60(pText->szText, sizeof(pText->szText), (unsigned long long)-1, szFormat, nullptr, pArgs);
    pText->szText[0x7F] = 0;
    return nWritten > 0x7F ? 0x7F : nWritten;
}
