typedef void* (*AllocFunc_140B00910)(unsigned long long nSize);
extern AllocFunc_140B00910 gpfn_00000001418A8548;   // 0x00000001418A8548

// Returns a newly allocated copy of szText with a backslash before every double quote and backslash, or null when the allocation fails.
// 0x0000000140B04430
char* sub_0000000140B04430(const char* szText)
{
    unsigned long long nOut = 0;
    unsigned long long nExtra = 0;
    unsigned long long nLength = 0;
    while (szText[nLength])
    {
        if (szText[nLength] == '"' || szText[nLength] == '\\')
            ++nExtra;
        ++nLength;
    }
    char* szResult = (char*)gpfn_00000001418A8548(nLength + nExtra + 1);
    if (!szResult)
        return 0;
    while (*szText)
    {
        if (*szText == '"' || *szText == '\\')
            szResult[nOut++] = '\\';
        szResult[nOut++] = *szText++;
    }
    szResult[nOut] = 0;
    return szResult;
}
