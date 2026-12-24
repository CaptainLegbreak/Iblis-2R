extern "C" unsigned long long strlen(const char* sz);
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
const char* sub_0000000140A37A80(unsigned long long nValue, char* pBuffer);   // 0x0000000140A37A80

inline unsigned long long TextLength(const char* szText)
{
    return *szText != 0 ? strlen(szText) : 0;
}

// Formats the value into a stack buffer and assigns the text to the output string.
// 0x0000000140A44C40
void* sub_0000000140A44C40(void* pUnused, void* pOut, unsigned long long nValue)
{
    char aBuffer[32];
    const char* szText = sub_0000000140A37A80(nValue, aBuffer);
    sub_000000014005CDB0((String_1400357E0*)pOut, (const char*)szText, TextLength(szText));
    return pOut;
}
