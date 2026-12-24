extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);

struct Key_14059D250
{
    const char* pText;
    unsigned long long nLength;
};

inline int CompareText_14059D250(const char* pA, unsigned long long nA, const char* pB, unsigned long long nB)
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
struct Entry_14059D250
{
    Key_14059D250 tKey;                     // 0x00
    char pad10[0x48];

    bool operator==(const Entry_14059D250& tOther) const
    {
        unsigned long long n = tOther.tKey.nLength < tKey.nLength ? tOther.tKey.nLength : tKey.nLength;
        if (n != 0 && memcmp(tKey.pText, tOther.tKey.pText, n) != 0)
            return false;
        return (int)tOther.tKey.nLength == (int)tKey.nLength;
    }
};

// A view of entries.
struct Span_14059D250
{
    Entry_14059D250* pData;                 // 0x00
    unsigned long long nCount;              // 0x08

    Entry_14059D250* begin() const { return pData; }
    Entry_14059D250* end() const { return pData + nCount; }
};

inline bool Equal_14059D250(const Entry_14059D250* pFirst, const Entry_14059D250* pLast, const Entry_14059D250* pOther, const Entry_14059D250* pOtherLast)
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
// 0x000000014059D250
bool sub_000000014059D250(const Span_14059D250* pLeft, const Span_14059D250* pRight)
{
    return Equal_14059D250(pLeft->begin(), pLeft->end(), pRight->begin(), pRight->end());
}
