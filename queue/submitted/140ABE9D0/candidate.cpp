extern "C" unsigned long long strlen(const char* sz);
void sub_000000014005CDA0(void* pString, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
const char* sub_0000000140AB1870(unsigned long long nValue, char* pBuffer);   // 0x0000000140AB1870

inline unsigned long long TextLength(const char* szText)
{
    return *szText != 0 ? strlen(szText) : 0;
}

// Formats the value into a stack buffer and assigns the text to the output string.
// 0x0000000140ABE9D0
void* sub_0000000140ABE9D0(void* pUnused, void* pOut, unsigned long long nValue)
{
    char aBuffer[32];
    const char* szText = sub_0000000140AB1870(nValue, aBuffer);
    sub_000000014005CDA0(pOut, szText, TextLength(szText));
    return pOut;
}
