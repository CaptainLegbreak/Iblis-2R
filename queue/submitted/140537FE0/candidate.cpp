// 0x0000000140537FE0  binary search (lower bound) over a sorted array of 0xB8-byte entries keyed by a counted string:
// returns the first entry whose name does not compare below the key (bytes first, then length).

extern "C" int __cdecl memcmp(const void* pFirst, const void* pSecond, unsigned long long nSize);
#pragma intrinsic(memcmp)

struct Text_140537FE0
{
    const char* pText;                  // 0x00
    unsigned long long nLength;         // 0x08
};

struct Entry_140537FE0
{
    Text_140537FE0 tName;               // 0x00
    char aUnk10[0xA8];
};

struct Array_140537FE0
{
    Entry_140537FE0* pData;             // 0x00
    unsigned long long nCount;          // 0x08
};

static inline int Compare_140537FE0(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nLength = nRight >= nLeft ? nLeft : nRight;
    if (nLength)
    {
        int nResult = memcmp(pLeft, pRight, nLength);
        if (nResult)
            return nResult;
    }
    return (int)nLeft - (int)nRight;
}

// 0x0000000140537FE0
Entry_140537FE0* sub_0000000140537FE0(const Array_140537FE0* pArray, const Text_140537FE0* pKey)
{
    Entry_140537FE0* pFirst = pArray->pData;
    Entry_140537FE0* pLast = pFirst + pArray->nCount;
    if (pFirst != pLast)
    {
        unsigned long long nKeyLength = pKey->nLength;
        const char* pKeyText = pKey->pText;
        do
        {
            Entry_140537FE0* pMid = pFirst + (pLast - pFirst) / 2;
            if (Compare_140537FE0(pMid->tName.pText, pMid->tName.nLength, pKeyText, nKeyLength) < 0)
                pFirst = pMid + 1;
            else
                pLast = pMid;
        } while (pFirst != pLast);
    }
    return pFirst;
}
