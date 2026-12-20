extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);   // 0x00000001415713E0

struct View_14051E390
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

struct Entry_14051E390
{
    View_14051E390 tName;           // 0x00
    unsigned char pad10[0x60];
};

struct Array_14051E390
{
    Entry_14051E390* pData;         // 0x00
    unsigned long long nCount;      // 0x08
};

inline int Compare_14051E390(const View_14051E390& a, const View_14051E390& b)
{
    unsigned long long n = b.nLength < a.nLength ? b.nLength : a.nLength;
    if (n)
    {
        int r = memcmp(a.pText, b.pText, n);
        if (r)
            return r;
    }
    return (int)(a.nLength - b.nLength);
}

// Lower bound by name: the first entry of the sorted array whose name is not less than the key.
// 0x000000014051E390
Entry_14051E390* sub_000000014051E390(const Array_14051E390* pArray, const View_14051E390* pKey)
{
    Entry_14051E390* pLast;
    Entry_14051E390* pFirst = pArray->pData;
    pLast = pFirst + pArray->nCount;
    if (pFirst != pLast)
    {
        View_14051E390 tKey;
        tKey.nLength = pKey->nLength;
        tKey.pText = pKey->pText;
        do
        {
            Entry_14051E390* pMid = pFirst + (pLast - pFirst) / 2;
            int r = Compare_14051E390(pMid->tName, tKey);
            pLast = r >= 0 ? pMid : pLast;
            pFirst = r >= 0 ? pFirst : pMid + 1;
        } while (pFirst != pLast);
    }
    return pFirst;
}
