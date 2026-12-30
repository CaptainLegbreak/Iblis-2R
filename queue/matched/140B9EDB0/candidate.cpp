extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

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

// A key that is one of several kinds; kinds 3 to 5 hold no text.
struct Key
{
    unsigned int nKind;                     // 0x00
    unsigned int unk04;
    const char* pText;                      // 0x08
    unsigned long long nLength;             // 0x10

    bool operator==(const Key& tOther) const
    {
        if (nKind == 3 || nKind == 4 || nKind == 5)
            return nKind == tOther.nKind;
        return nKind == tOther.nKind && TextView(pText, nLength) == TextView(tOther.pText, tOther.nLength);
    }
};
struct Entry
{
    Key tKey;                               // 0x00
    Key tValue;                             // 0x18
};

// The first entry with this key, or the end.
// 0x0000000140B9EDB0
Entry* sub_0000000140B9EDB0(Entry* pFirst, Entry* pLast, const Key& tKey)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->tKey == tKey)
            break;
    }
    return pFirst;
}
