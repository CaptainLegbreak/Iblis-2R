typedef char* va_list;
extern "C" void __cdecl __va_start(va_list* pArgs, ...);
#pragma intrinsic(__va_start)

int sub_0000000140776E40(char* pBuffer, unsigned long long nBufferSize, unsigned long long nMaxCount, const char* szFormat, void* pUnused, va_list pArgs);   // 0x0000000140776E40

struct ShortText_140EC3160
{
    char szText[9];         // 0x00
};

// 0x0000000140EC3160
unsigned int sub_0000000140EC3160(ShortText_140EC3160* pText, const char* szFormat, ...)
{
    va_list pArgs;
    __va_start(&pArgs, szFormat);
    unsigned int nWritten = sub_0000000140776E40(pText->szText, sizeof(pText->szText), (unsigned long long)-1, szFormat, nullptr, pArgs);
    pText->szText[8] = 0;
    return nWritten > 8 ? 8 : nWritten;
}
