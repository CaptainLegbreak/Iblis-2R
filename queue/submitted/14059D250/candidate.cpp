extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);

struct Key_14059D250
{
    const char* pText;
    unsigned long long nLength;
};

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
    bool operator==(TextView tOther) const { return Compare(tOther) == 0; }
};
// A 0x58-byte entry compared by its name.
struct Entry_14059D250
{
    Key_14059D250 tKey;                     // 0x00
    char pad10[0x48];

    bool operator==(const Entry_14059D250& tOther) const { return TextView(tKey.pText, tKey.nLength).Compare(TextView(tOther.tKey.pText, tOther.tKey.nLength)) == 0; }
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
