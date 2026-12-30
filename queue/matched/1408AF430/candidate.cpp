// 0x00000001408AF430  binary search (lower bound) over a sorted array of 0x30-byte entries keyed by a counted string:
// returns the first entry whose name does not compare below the key (bytes first, then length).

extern "C" int __cdecl memcmp(const void* pFirst, const void* pSecond, unsigned long long nSize);
#pragma intrinsic(memcmp)

struct Text_1408AF430
{
    const char* pText;                  // 0x00
    unsigned long long nLength;         // 0x08
};

struct Entry_1408AF430
{
    Text_1408AF430 tName;               // 0x00
    char aUnk10[0x20];
};

struct Array_1408AF430
{
    Entry_1408AF430* pData;             // 0x00
    unsigned long long nCount;          // 0x08
};

// Bytes first, then lengths.
inline int CompareText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nCompare = nLeft;
    if (nRight < nLeft)
        nCompare = nRight;
    if (nCompare)
    {
        int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)(nLeft - nRight);
}
// Text that belongs to someone else.
struct TextView
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08

    TextView(const char* pTextIn, unsigned long long nLengthIn) : pText(pTextIn), nLength(nLengthIn) {}
    int Compare(TextView tOther) const { return CompareText(pText, nLength, tOther.pText, tOther.nLength); }
};
// 0x00000001408AF430
Entry_1408AF430* sub_00000001408AF430(const Array_1408AF430* pArray, const Text_1408AF430* pKey)
{
    Entry_1408AF430* pFirst = pArray->pData;
    Entry_1408AF430* pLast = pFirst + pArray->nCount;
    if (pFirst != pLast)
    {
        do
        {
            Entry_1408AF430* pMid = pFirst + (pLast - pFirst) / 2;
            if (TextView(pMid->tName.pText, pMid->tName.nLength).Compare(TextView(pKey->pText, pKey->nLength)) < 0)
                pFirst = pMid + 1;
            else
                pLast = pMid;
        } while (pFirst != pLast);
    }
    return pFirst;
}
