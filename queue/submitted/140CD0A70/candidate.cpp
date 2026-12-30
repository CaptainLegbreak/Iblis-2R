extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);

// Text that belongs to someone else.
struct TextView
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08

    TextView(const char* pTextIn, unsigned long long nLengthIn) : pText(pTextIn), nLength(nLengthIn) {}
    int Compare(const TextView& tOther) const;
};

struct Node_140CD0A70
{
    Node_140CD0A70* pParent;                // 0x00
    Node_140CD0A70* pLeft;                  // 0x08
    Node_140CD0A70* pRight;                 // 0x10
    void* pUnk18;                           // 0x18
    TextView tKey;                          // 0x20
};
struct Tree_140CD0A70
{
    Node_140CD0A70* pRoot;                  // 0x00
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
inline int TextView::Compare(const TextView& tOther) const { return CompareText(pText, nLength, tOther.pText, tOther.nLength); }

// The entry after this one, in order.
inline Node_140CD0A70* Next(Node_140CD0A70* pNode)
{
    if (pNode->pRight)
    {
        pNode = pNode->pRight;
        while (pNode->pLeft)
            pNode = pNode->pLeft;
    }
    else
    {
        Node_140CD0A70* pParent = pNode->pParent;
        while (pNode == pParent->pRight)
        {
            pNode = pParent;
            pParent = pParent->pParent;
        }
        if (pNode->pRight != pParent)
            pNode = pParent;
    }
    return pNode;
}
struct TreePlace_140CD0A70
{
    Node_140CD0A70* p;

    TreePlace_140CD0A70& operator++()
    {
        p = Next(p);
        return *this;
    }
};
inline unsigned long long Distance(TreePlace_140CD0A70 tFirst, const TreePlace_140CD0A70& tLast)
{
    unsigned long long nCount = 0;
    for (; tFirst.p != tLast.p; ++tFirst)
        ++nCount;
    return nCount;
}

inline Node_140CD0A70* Find(Node_140CD0A70* pNode, const TextView& tKey)
{
    while (pNode)
    {
        if (TextView(pNode->tKey.pText, pNode->tKey.nLength).Compare(tKey) < 0)
            pNode = pNode->pRight;
        else if (tKey.Compare(TextView(pNode->tKey.pText, pNode->tKey.nLength)) < 0)
            pNode = pNode->pLeft;
        else
            return pNode;
    }
    return nullptr;
}

// Counts the entries whose text equals the given one (0 or 1 in this tree of single entries).
// 0x0000000140CD0A70
unsigned long long sub_0000000140CD0A70(Tree_140CD0A70* pTree, const TextView* pKey)
{
    const TreePlace_140CD0A70 tFound = { Find(pTree->pRoot, *pKey) };
    unsigned long long nCount;
    if (!tFound.p)
        nCount = 0;
    else
    {
        TreePlace_140CD0A70 tFirst = tFound;
        TreePlace_140CD0A70 tLast = tFirst;
        ++tLast;
        nCount = Distance(tFirst, tLast);
    }
    return nCount;
}
