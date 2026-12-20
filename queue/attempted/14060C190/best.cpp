extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);

struct Key_14060C190
{
    const char* pText;
    unsigned long long nLength;
};

inline int CompareText_14060C190(const char* pA, unsigned long long nA, const char* pB, unsigned long long nB)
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

// A 0x58-byte entry compared by its name.
struct Entry_14060C190
{
    Key_14060C190 tKey;                     // 0x00
    char pad10[0x48];

    bool operator==(const Entry_14060C190& tOther) const
    {
        unsigned long long n = tOther.tKey.nLength < tKey.nLength ? tOther.tKey.nLength : tKey.nLength;
        if (n != 0 && memcmp(tKey.pText, tOther.tKey.pText, n) != 0)
            return false;
        return (int)tOther.tKey.nLength == (int)tKey.nLength;
    }
};

// A view of entries.
struct Span_14060C190
{
    Entry_14060C190* pData;                 // 0x00
    unsigned long long nCount;              // 0x08

    Entry_14060C190* begin() const { return pData; }
    Entry_14060C190* end() const { return pData + nCount; }
};

inline bool Equal_14060C190(const Entry_14060C190* pFirst, const Entry_14060C190* pLast, const Entry_14060C190* pOther, const Entry_14060C190* pOtherLast)
{
    if (pLast - pFirst != pOtherLast - pOther)
        return false;
    for (; pFirst != pLast; ++pFirst, ++pOther)
    {
        if (!(*pFirst == *pOther))
            return false;
    }
    return true;
}

// Whether two lists hold the same names in the same order.
// 0x000000014060C190
bool sub_000000014060C190(const Span_14060C190* pLeft, const Span_14060C190* pRight)
{
    return Equal_14060C190(pLeft->begin(), pLeft->end(), pRight->begin(), pRight->end());
}
