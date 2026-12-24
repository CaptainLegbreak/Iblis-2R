// Finds where a key would go in a tree keyed by (kind, name): the parent node and the child slot to link a new node
// into, or the node already holding the key with no slot. Kinds 3 and 4 compare by kind alone.
extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);
#pragma intrinsic(memcmp)
typedef unsigned long long U64;

struct TreeNode_1400A00B0
{
    TreeNode_1400A00B0* pParent;
    TreeNode_1400A00B0* pLeft;
    TreeNode_1400A00B0* pRight;
    char bIsNil;
};
TreeNode_1400A00B0* sub_00000001400A00B0(TreeNode_1400A00B0* pNode);   // 0x00000001400A00B0

struct Key_140BEE9B0
{
    unsigned int nKind;                     // 0x00
    const char* pData;                      // 0x08
    U64 nSize;                              // 0x10
};

inline int Compare_140BEE9B0(const char* ad, U64 as, const char* bd, U64 bs)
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

inline bool Less_140BEE9B0(unsigned int nKind, const Key_140BEE9B0& a, const Key_140BEE9B0& b)
{
    bool bLess = nKind < b.nKind;
    if (nKind == b.nKind && nKind - 3 > 1)
        bLess = Compare_140BEE9B0(a.pData, a.nSize, b.pData, b.nSize) < 0;
    return bLess;
}

inline bool Less_140BEE9B0(const Key_140BEE9B0& a, const Key_140BEE9B0& b)
{
    bool bLess = a.nKind < b.nKind;
    if (a.nKind == b.nKind && a.nKind - 3 > 1)
        bLess = Compare_140BEE9B0(a.pData, a.nSize, b.pData, b.nSize) < 0;
    return bLess;
}

// the anchor's first word is the root; a node's is its parent
struct Node_140BEE9B0
{
    Node_140BEE9B0* pParent;                // 0x00
    Node_140BEE9B0* pRight;                 // 0x08
    Node_140BEE9B0* pLeft;                  // 0x10
    U64 nFlags;                             // 0x18
    Key_140BEE9B0 tKey;                     // 0x20
};

struct InsertPos_140BEE9B0
{
    Node_140BEE9B0* pNode;
    Node_140BEE9B0** ppSlot;
};

struct Tree_140BEE9B0
{
    Node_140BEE9B0* pRoot;                  // 0x00
    Node_140BEE9B0* pFirst;                 // 0x08

    InsertPos_140BEE9B0 FindInsertPos(const Key_140BEE9B0& tKey);
};

// 0x0000000140BEE9B0
InsertPos_140BEE9B0 Tree_140BEE9B0::FindInsertPos(const Key_140BEE9B0& tKey)
{
    Node_140BEE9B0* pParent = reinterpret_cast<Node_140BEE9B0*>(this);
    Node_140BEE9B0* pNode = pRoot;
    Node_140BEE9B0* pPrev;
    bool bLess;
    if (!pNode)
        goto Less;
    {
    unsigned int nKind = tKey.nKind;
    do
    {
        pParent = pNode;
        bLess = Less_140BEE9B0(nKind, tKey, pNode->tKey);
        pNode = bLess ? pNode->pRight : pNode->pLeft;
    } while (pNode);
    }
    if (bLess)
    {
    Less:
        if (pParent == pFirst)
            return { pParent, &pParent->pRight };
        pPrev = (Node_140BEE9B0*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
        if (Less_140BEE9B0(pPrev->tKey, tKey))
            return { pParent, &pParent->pRight };
        return { pPrev, nullptr };
    }
    pPrev = pParent;
    if (Less_140BEE9B0(pPrev->tKey, tKey))
        return { pParent, &pParent->pLeft };
    return { pPrev, nullptr };
}
