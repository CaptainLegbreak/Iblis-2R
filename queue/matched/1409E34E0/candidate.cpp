// 0x00000001409E34E0  removes a suffix from a string when it ends with it, along with the spaces, '+', '-' and '_'
// before the suffix.

extern "C" unsigned long long __cdecl strlen(const char* pString);
#pragma intrinsic(strlen)

// 0x00000001409E34E0
void sub_00000001409E34E0(char* pString, const char* pSuffix)
{
    int nLength = (int)strlen(pString);
    int nSuffix = (int)strlen(pSuffix);
    if (nLength <= nSuffix)
        return;
    int i;
    for (i = 1; i <= nSuffix; ++i)
    {
        if (pString[nLength - i] != pSuffix[nSuffix - i])
            break;
    }
    if (i <= nSuffix)
        return;
    int nEnd = nLength - nSuffix - 1;
    while (nEnd > 0)
    {
        char c = pString[nEnd];
        if (c != ' ' && c != '+' && c != '-' && c != '_')
            break;
        --nEnd;
    }
    if (nEnd > 0)
        pString[nEnd + 1] = 0;
}
