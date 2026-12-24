// The nodes of a tree keyed by (kind, name) that hold a key. Kinds 3 and 4 compare by kind alone.
extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);
#pragma intrinsic(memcmp)
typedef unsigned long long U64;


struct Key_140C6A480
{
    unsigned int nKind;                     // 0x00
    const char* pData;                      // 0x08
    U64 nSize;                              // 0x10
};

inline int Compare_140C6A480(const char* ad, U64 as, const char* bd, U64 bs)
{
    const bool bShort = bs >= as;
    U64 size = bShort ? as : bs;
    const char* const& adRef = ad;
    if (bShort ? as : bs)
    {
        int result = memcmp(adRef, bd, size);
        if (result)
            return result;
    }
    return (int)as - (int)bs;
}

inline bool Less_140C6A480(unsigned int nKind, const Key_140C6A480& a, const Key_140C6A480& b)
{
    bool bLess = nKind < b.nKind;
    if (nKind == b.nKind && nKind - 3 > 1)
        bLess = Compare_140C6A480(a.pData, a.nSize, b.pData, b.nSize) < 0;
    return bLess;
}

inline bool Less_140C6A480(const Key_140C6A480& a, const Key_140C6A480& b)
{
    bool bLess = a.nKind < b.nKind;
    const bool bNamed = a.nKind - 3 > 1;
    if (a.nKind == b.nKind && bNamed)
        bLess = Compare_140C6A480(a.pData, a.nSize, b.pData, b.nSize) < 0;
    return bLess;
}

// the anchor's first word is the root; a node's is its parent
struct Node_140C6A480
{
    Node_140C6A480* pParent;                // 0x00
    Node_140C6A480* pLeft;                  // 0x08
    Node_140C6A480* pRight;                 // 0x10
    U64 nFlags;                             // 0x18
    Key_140C6A480 tKey;                     // 0x20
};

inline Node_140C6A480* Next(Node_140C6A480* pX)
{
    if (pX->pRight)
    {
        Node_140C6A480* pNext = pX->pRight;
        while (pNext->pLeft)
            pNext = pNext->pLeft;
        return pNext;
    }
    Node_140C6A480* pY = pX->pParent;
    while (pX == pY->pRight)
    {
        pX = pY;
        pY = pY->pParent;
    }
    return pX->pRight != pY ? pY : pX;
}
struct Range_140C6A480
{
    Node_140C6A480* pFirst;
    Node_140C6A480* pLast;
};
struct Tree_140C6A480
{
    Node_140C6A480* pRoot;                  // 0x00
    Range_140C6A480 EqualRange(const Key_140C6A480& tKey);
};
// The one node with that key and the node after it, or an empty range where the key would go.
// 0x0000000140C6A480
Range_140C6A480 Tree_140C6A480::EqualRange(const Key_140C6A480& tKey)
{
    Node_140C6A480* p = pRoot;
    Node_140C6A480* pBound = reinterpret_cast<Node_140C6A480*>(this);
    while (p)
    {
        if (Less_140C6A480(p->tKey, tKey))
        {
            p = p->pRight;
        }
        else if (Less_140C6A480(tKey, p->tKey))
        {
            pBound = p;
            p = p->pLeft;
        }
        else
        {
            Node_140C6A480* const pNext = Next(p);
            return { p, pNext };
        }
    }
    return { pBound, pBound };
}
