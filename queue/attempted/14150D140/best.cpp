// Finds where a wide-string key would go in its tree: the parent node and the child slot to link a new node into, or
// the node already holding the key with no slot.
typedef unsigned long long U64;

struct TreeNode_1400B0EC0
{
    TreeNode_1400B0EC0* pParent;
    TreeNode_1400B0EC0* pLeft;
    TreeNode_1400B0EC0* pRight;
    char bIsNil;
};
TreeNode_1400B0EC0* sub_00000001400B0EC0(TreeNode_1400B0EC0* pNode);   // 0x00000001400B0EC0

struct WKey_14150D140
{
    const wchar_t* pData;                   // 0x00
    U64 nSize;                              // 0x08
};

inline int CompareChars_14150D140(const wchar_t* a, const wchar_t* b, U64 n)
{
    for (; n; --n, ++a, ++b)
    {
        if (*a != *b)
            return *a < *b ? -1 : 1;
    }
    return 0;
}

inline int Compare_14150D140(const WKey_14150D140& a, const WKey_14150D140& b)
{
    U64 size = b.nSize >= a.nSize ? a.nSize : b.nSize;
    if (size)
    {
        int result = CompareChars_14150D140(a.pData, b.pData, size);
        if (result)
            return result;
    }
    return (int)a.nSize - (int)b.nSize;
}

// the anchor's first word is the root; a node's is its parent
struct Node_14150D140
{
    Node_14150D140* pParent;                // 0x00
    Node_14150D140* pRight;                 // 0x08
    Node_14150D140* pLeft;                  // 0x10
    U64 nFlags;                             // 0x18
    WKey_14150D140 tKey;                    // 0x20
};

struct InsertPos_14150D140
{
    Node_14150D140* pNode;
    Node_14150D140** ppSlot;
};

struct Tree_14150D140
{
    Node_14150D140* pRoot;                  // 0x00
    Node_14150D140* pFirst;                 // 0x08

    InsertPos_14150D140 FindInsertPos(const WKey_14150D140& tKey);
};

// 0x000000014150D140
InsertPos_14150D140 Tree_14150D140::FindInsertPos(const WKey_14150D140& tKey)
{
    Node_14150D140* pParent = reinterpret_cast<Node_14150D140*>(this);
    Node_14150D140* pNode = pRoot;
    Node_14150D140* pPrev;
    bool bLess;
    if (!pNode)
        goto Less;
    do
    {
        pParent = pNode;
        bLess = Compare_14150D140(tKey, pNode->tKey) < 0;
        pNode = bLess ? pNode->pRight : pNode->pLeft;
    } while (pNode);
    if (bLess)
    {
    Less:
        if (pParent == pFirst)
            return { pParent, &pParent->pRight };
        pPrev = (Node_14150D140*)sub_00000001400B0EC0((TreeNode_1400B0EC0*)pParent);
        if (Compare_14150D140(pPrev->tKey, tKey) < 0)
            return { pParent, &pParent->pRight };
        return { pPrev, nullptr };
    }
    pPrev = pParent;
    if (Compare_14150D140(pPrev->tKey, tKey) < 0)
        return { pParent, &pParent->pLeft };
    return { pPrev, nullptr };
}
