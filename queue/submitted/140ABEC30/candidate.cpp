// Appends the opening brace for one-line or multi-line text output.
extern "C" unsigned long long strlen(const char* sz);
void sub_000000014005CDA0(void* pString, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0

inline unsigned long long TextLength(const char* szText)
{
    return *szText != 0 ? strlen(szText) : 0;
}

// 0x0000000140ABEC30
void* sub_0000000140ABEC30(void* pUnused, void* pOut, void* pArg3, void* pArg4, void* pArg5, bool bSingleLine)
{
    const char* szText = bSingleLine ? " { " : " {\n";
    sub_000000014005CDA0(pOut, szText, TextLength(szText));
    return pOut;
}
