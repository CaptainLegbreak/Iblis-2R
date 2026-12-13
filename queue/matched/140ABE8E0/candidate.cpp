extern "C" unsigned long long strlen(const char* sz);
// Appends "true" or "false" to a string.
void sub_000000014005CDA0(void* pString, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0

inline unsigned long long TextLength(const char* szText)
{
    return *szText != 0 ? strlen(szText) : 0;
}

// 0x0000000140ABE8E0
void* sub_0000000140ABE8E0(void* pUnused, void* pOut, bool bValue)
{
    const char* szText = bValue ? "true" : "false";
    sub_000000014005CDA0(pOut, szText, TextLength(szText));
    return pOut;
}
