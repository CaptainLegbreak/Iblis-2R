extern "C" unsigned long long strlen(const char* sz);
// Appends "true" or "false" to a string.
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

inline unsigned long long TextLength(const char* szText)
{
    return *szText != 0 ? strlen(szText) : 0;
}

// 0x0000000140ABE8E0
void* sub_0000000140ABE8E0(void* pUnused, void* pOut, bool bValue)
{
    const char* szText = bValue ? "true" : "false";
    sub_000000014005CDA0((String_140035890*)pOut, (const char*)szText, TextLength(szText));
    return pOut;
}
