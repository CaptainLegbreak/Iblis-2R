extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)

struct StringView_140AB22B0
{
    const char* pData;
    unsigned long long nSize;
};

// find_first_not_of on a {data, size} view: the first position at or after nPos whose character is not in szSet;
// nPos itself when the set is empty, -1 (npos) when nPos is past the end or every character is in the set.
// 0x0000000140AB22B0
unsigned long long sub_0000000140AB22B0(const StringView_140AB22B0* pView, const char* szSet, unsigned long long nPos)
{
    unsigned long long nCount = *szSet ? strlen(szSet) : 0;
    const char* pData = pView->pData;
    unsigned long long nSize = pView->nSize;
    if (nPos > nSize)
        return (unsigned long long)-1;
    if (nCount == 0)
        return nPos;
    for (; nPos < nSize; ++nPos)
    {
        for (unsigned long long i = 0;; ++i)
        {
            if (i >= nCount)
                return nPos;
            if (pData[nPos] == szSet[i])
                break;
        }
    }
    return (unsigned long long)-1;
}
