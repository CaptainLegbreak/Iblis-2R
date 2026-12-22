// Finds where a key would go in a tree keyed by (kind, name): the parent node and the child slot to link a new node
// into, or the node already holding the key with no slot. Kinds 3 and 4 compare by kind alone.
extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);
#pragma intrinsic(memcmp)
typedef unsigned long long U64;

struct TreeNode_1400B0EC0
{
    TreeNode_1400B0EC0* pParent;
    TreeNode_1400B0EC0* pLeft;
    TreeNode_1400B0EC0* pRight;
    char bIsNil;
};
TreeNode_1400B0EC0* sub_00000001400B0EC0(TreeNode_1400B0EC0* pNode);   // 0x00000001400B0EC0

struct Key_140C69E00
{
    unsigned int nKind;                     // 0x00
    const char* pData;                      // 0x08
    U64 nSize;                              // 0x10
};

inline int Compare_140C69E00(const char* ad, U64 as, const char* bd, U64 bs)
{
    U64 size = bs >= as ? as : bs;
    const char* const& adRef = ad;
    if (size)
    {
        int result = memcmp(adRef, bd, size);
        if (result)
            return result;
    }
    return (int)as - (int)bs;
}

inline bool Less_140C69E00(unsigned int nKind, const Key_140C69E00& a, const Key_140C69E00& b)
{
    bool bLess = nKind < b.nKind;
    if (nKind == b.nKind && nKind - 3 > 1)
        bLess = Compare_140C69E00(a.pData, a.nSize, b.pData, b.nSize) < 0;
    return bLess;
}

inline bool Less_140C69E00(const Key_140C69E00& a, const Key_140C69E00& b)
{
    bool bLess = a.nKind < b.nKind;
    if (a.nKind == b.nKind && a.nKind - 3 > 1)
        bLess = Compare_140C69E00(a.pData, a.nSize, b.pData, b.nSize) < 0;
    return bLess;
}

// the anchor's first word is the root; a node's is its parent
struct Node_140C69E00
{
    Node_140C69E00* pParent;                // 0x00
    Node_140C69E00* pRight;                 // 0x08
    Node_140C69E00* pLeft;                  // 0x10
    U64 nFlags;                             // 0x18
    Key_140C69E00 tKey;                     // 0x20
};

struct InsertPos_140C69E00
{
    Node_140C69E00* pNode;
    Node_140C69E00** ppSlot;
};

struct Tree_140C69E00
{
    Node_140C69E00* pRoot;                  // 0x00
    Node_140C69E00* pFirst;                 // 0x08

    InsertPos_140C69E00 FindInsertPos(const Key_140C69E00& tKey);
};

// 0x0000000140C69E00
InsertPos_140C69E00 Tree_140C69E00::FindInsertPos(const Key_140C69E00& tKey)
{
    Node_140C69E00* pParent = reinterpret_cast<Node_140C69E00*>(this);
    Node_140C69E00* pNode = pRoot;
    Node_140C69E00* pPrev;
    bool bLess;
    if (!pNode)
        goto Less;
    {
    unsigned int nKind = tKey.nKind;
    do
    {
        pParent = pNode;
        bLess = Less_140C69E00(nKind, tKey, pNode->tKey);
        pNode = bLess ? pNode->pRight : pNode->pLeft;
    } while (pNode);
    }
    if (bLess)
    {
    Less:
        if (pParent == pFirst)
            return { pParent, &pParent->pRight };
        pPrev = (Node_140C69E00*)sub_00000001400B0EC0((TreeNode_1400B0EC0*)pParent);
        if (Less_140C69E00(pPrev->tKey, tKey))
            return { pParent, &pParent->pRight };
        return { pPrev, nullptr };
    }
    pPrev = pParent;
    if (Less_140C69E00(pPrev->tKey, tKey))
        return { pParent, &pParent->pLeft };
    return { pPrev, nullptr };
}
