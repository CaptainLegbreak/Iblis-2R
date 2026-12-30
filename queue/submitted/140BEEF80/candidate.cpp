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

    bool operator<(const Key& tOther) const
    {
        const unsigned int nMine = nKind;
        bool bResult = nMine < tOther.nKind;
        if (nMine == tOther.nKind && nMine != 3 && nMine != 4)
            bResult = TextView(pText, nLength).Compare(TextView(tOther.pText, tOther.nLength)) < 0;
        return bResult;
    }
};
struct Node
{
    Node* pParent;                          // 0x00
    Node* pLeft;                            // 0x08
    Node* pRight;                           // 0x10
    unsigned long long unk18;
    Key tKey;                               // 0x20
};

// The first entry whose key isn't less than this one; pResult when there is none.
// 0x0000000140BEEF80
Node* sub_0000000140BEEF80(void* pUnused, Node* pNode, Node* pResult, const Key* pKey)
{
    Node* pBest = pResult;
    while (pNode)
    {
        if (!(pNode->tKey < *pKey))
        {
            pBest = pNode;
            pNode = pNode->pLeft;
        }
        else
            pNode = pNode->pRight;
    }
    return pBest;
}
