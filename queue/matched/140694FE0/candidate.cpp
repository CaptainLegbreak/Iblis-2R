extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);

struct Key_140694FE0
{
    const char* pText;
    unsigned long long nLength;
};

inline int CompareText_140694FE0(const char* pA, unsigned long long nA, const char* pB, unsigned long long nB)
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

// A 0xD8-byte entry sorted by its key.
struct Entry_140694FE0
{
    Key_140694FE0 tKey;                     // 0x00
    char pad10[0xC8];
};

struct Table_140694FE0
{
    Entry_140694FE0* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
};

// The first entry whose key is not less than tKey (binary search).
// 0x0000000140694FE0
Entry_140694FE0* sub_0000000140694FE0(const Table_140694FE0* pThis, const Key_140694FE0& tKey)
{
    Entry_140694FE0* pFirst = pThis->pData;
    Entry_140694FE0* pLast = pThis->pData + pThis->nCount;
    if (pFirst != pLast)
    {
        unsigned long long nLength = tKey.nLength;
        const char* pText = tKey.pText;
        do
        {
            Entry_140694FE0* pMid = pFirst + (pLast - pFirst) / 2;
            if (CompareText_140694FE0(pMid->tKey.pText, pMid->tKey.nLength, pText, nLength) < 0)
                pFirst = pMid + 1;
            else
                pLast = pMid;
        } while (pFirst != pLast);
    }
    return pFirst;
}
