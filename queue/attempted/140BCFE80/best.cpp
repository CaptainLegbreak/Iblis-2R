// Compares at most nCount characters, stopping at the first difference or at the end of the first string.
inline int CompareN_140BCFE80(const char* pA, const char* pB, unsigned long long nCount)
{
    int nResult = 0;
    while (nCount)
    {
        int a = (unsigned char)*pA++;
        int b = (unsigned char)*pB++;
        --nCount;
        if (!a || a != b)
        {
            nResult = a - b;
            break;
        }
    }
    return nResult;
}

struct StringView_140BCFE80
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Url_140BCFE80
{
    char pad00[0x28];
    const char* szQuery;                    // 0x28
};

// Looks a parameter up in the URL's query ("a=1&b&c=3"): sets *pValue to its value and returns true when found
// (a parameter given without a value leaves *pValue empty).
// 0x0000000140BCFE80
bool sub_0000000140BCFE80(const Url_140BCFE80* pUrl, const char* szName, StringView_140BCFE80* pValue)
{
    pValue->pData = nullptr;
    pValue->nSize = 0;
    const char* p = pUrl->szQuery;
    if (!p)
        return false;
    for (;;)
    {
        const char* pStart = p;
        const char* pFound = nullptr;
        char c;
        while ((c = *p) != 0 && c != '&')
        {
            const char* pNext = p + 1;
            if (c == '=')
            {
                int nCompare = CompareN_140BCFE80(pStart, szName, p - pStart);
                p = pNext;
                if (nCompare == 0)
                    pFound = pNext;
                continue;
            }
            p = pNext;
        }
        if (pFound)
        {
            pValue->pData = pFound;
            pValue->nSize = p - pFound;
            return true;
        }
        if (CompareN_140BCFE80(pStart, szName, p - pStart) == 0)
            return true;
        if (!c)
            return false;
        ++p;
    }
}
