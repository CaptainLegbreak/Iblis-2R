typedef void* (*AllocFunc_140B7A880)(unsigned long long nSize);
extern AllocFunc_140B7A880 gpfn_0000000141998558;   // 0x0000000141998558

// Returns a newly allocated copy of szText with a backslash before every double quote and backslash, or null when the allocation fails.
// 0x0000000140B7E3A0
char* sub_0000000140B7E3A0(const char* szText)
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
    char* szResult = (char*)gpfn_0000000141998558(nLength + nExtra + 1);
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
