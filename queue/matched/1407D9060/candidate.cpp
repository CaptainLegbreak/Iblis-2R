extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);

struct Key_1407D9060
{
    const char* pText;
    unsigned long long nLength;
};

inline int CompareText_1407D9060(const char* pA, unsigned long long nA, const char* pB, unsigned long long nB)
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

// A 0x28-byte entry sorted by its key.
struct Entry_1407D9060
{
    Key_1407D9060 tKey;                     // 0x00
    char pad10[0x18];
};

// The first entry in [pFirst, pLast) whose key is greater than tKey (binary search).
// 0x00000001407D9060
Entry_1407D9060* sub_00000001407D9060(Entry_1407D9060* pFirst, Entry_1407D9060* pLast, const Key_1407D9060& tKey)
{
    if (pFirst != pLast)
    {
        unsigned long long nLength = tKey.nLength;
        const char* pText = tKey.pText;
        do
        {
            Entry_1407D9060* pMid = pFirst + (pLast - pFirst) / 2;
            if (CompareText_1407D9060(pText, nLength, pMid->tKey.pText, pMid->tKey.nLength) >= 0)
                pFirst = pMid + 1;
            else
                pLast = pMid;
        } while (pFirst != pLast);
    }
    return pFirst;
}
