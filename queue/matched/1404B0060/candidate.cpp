extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);

struct Key_1404B0060
{
    const char* pText;
    unsigned long long nLength;
};

inline int CompareText_1404B0060(const char* pA, unsigned long long nA, const char* pB, unsigned long long nB)
{
    unsigned long long n = nB >= nA ? nA : nB;
    if (n != 0)
    {
        int nResult = memcmp(pA, pB, n);
        if (nResult != 0)
            return nResult;
    }
    return (int)(nA - nB);
}

// A 0x70-byte entry sorted by its key.
struct Entry_1404B0060
{
    Key_1404B0060 tKey;                     // 0x00
    char pad10[0x60];
};

struct Table_1404B0060
{
    Entry_1404B0060* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
};

// The first entry whose key is not less than tKey (binary search).
// 0x00000001404B0060
Entry_1404B0060* sub_00000001404B0060(const Table_1404B0060* pThis, const Key_1404B0060& tKey)
{
    Entry_1404B0060* pFirst = pThis->pData;
    Entry_1404B0060* pLast = pThis->pData + pThis->nCount;
    if (pFirst != pLast)
    {
        unsigned long long nLength = tKey.nLength;
        const char* pText = tKey.pText;
        do
        {
            Entry_1404B0060* pMid = pFirst + (pLast - pFirst) / 2;
            if (CompareText_1404B0060(pMid->tKey.pText, pMid->tKey.nLength, pText, nLength) < 0)
                pFirst = pMid + 1;
            else
                pLast = pMid;
        } while (pFirst != pLast);
    }
    return pFirst;
}
