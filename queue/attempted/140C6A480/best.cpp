extern "C" int memcmp(const void* p1, const void* p2, unsigned long long nSize);

// A key: a type, and for types other than 3 and 4 a name compared bytewise.
struct Key_140C6A480
{
    unsigned int nType;                     // 0x00
    const char* pName;                      // 0x08
    unsigned long long nNameLength;         // 0x10
};

static inline bool KeyLess_140C6A480(const Key_140C6A480& a, const Key_140C6A480& b)
{
    bool bLess = a.nType < b.nType;
    if (a.nType == b.nType && a.nType - 3 > 1)
    {
        unsigned long long nLength = a.nNameLength < b.nNameLength ? a.nNameLength : b.nNameLength;
        int nResult = nLength ? memcmp(a.pName, b.pName, nLength) : 0;
        if (nResult == 0)
            nResult = (int)(a.nNameLength - b.nNameLength);
        bLess = nResult < 0;
    }
    return bLess;
}

struct Node_140C6A480
{
    Node_140C6A480* pParent;                // 0x00
    Node_140C6A480* pLeft;                  // 0x08
    Node_140C6A480* pRight;                 // 0x10
    char aUnk18[8];
    Key_140C6A480 tKey;                     // 0x20
};

static inline Node_140C6A480* Next_140C6A480(Node_140C6A480* pNode)
{
    if (pNode->pRight)
    {
        pNode = pNode->pRight;
        while (pNode->pLeft)
            pNode = pNode->pLeft;
    }
    else
    {
        Node_140C6A480* pParent = pNode->pParent;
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

struct Range_140C6A480
{
    Node_140C6A480* pFirst;
    Node_140C6A480* pLast;
};

// An ordered map of keyed nodes whose header is the tree itself (root at 0x00).
struct Map_140C6A480
{
    Node_140C6A480* pRoot;                  // 0x00

    Range_140C6A480 sub_0000000140C6A480(const Key_140C6A480& tKey);
};

// Returns the range of nodes equal to the key: the node and the one after it, or an empty range at the place the
// key would go.
// 0x0000000140C6A480
Range_140C6A480 Map_140C6A480::sub_0000000140C6A480(const Key_140C6A480& tKey)
{
    Node_140C6A480* pEnd = (Node_140C6A480*)this;
    Node_140C6A480* pNode = pRoot;
    while (pNode)
    {
        if (KeyLess_140C6A480(pNode->tKey, tKey))
            pNode = pNode->pRight;
        else if (KeyLess_140C6A480(tKey, pNode->tKey))
        {
            pEnd = pNode;
            pNode = pNode->pLeft;
        }
        else
        {
            Range_140C6A480 tRange;
            tRange.pFirst = pNode;
            tRange.pLast = Next_140C6A480(pNode);
            return tRange;
        }
    }
    Range_140C6A480 tRange;
    tRange.pFirst = pEnd;
    tRange.pLast = pEnd;
    return tRange;
}
