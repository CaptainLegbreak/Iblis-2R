extern "C" unsigned long long strlen(const char* sz);
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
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
    sub_000000014005CDA0((String_140035890*)pOut, (const char*)szText, TextLength(szText));
    return pOut;
}
