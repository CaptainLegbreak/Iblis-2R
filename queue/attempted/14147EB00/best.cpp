// Finds where a wide-string key would go in its tree: the parent node and the child slot to link a new node into, or
// the node already holding the key with no slot.
typedef unsigned long long U64;

struct TreeNode_1400A00B0
{
    TreeNode_1400A00B0* pParent;
    TreeNode_1400A00B0* pLeft;
    TreeNode_1400A00B0* pRight;
    char bIsNil;
};
TreeNode_1400A00B0* sub_00000001400A00B0(TreeNode_1400A00B0* pNode);   // 0x00000001400A00B0

struct WKey_14147EB00
{
    const wchar_t* pData;                   // 0x00
    U64 nSize;                              // 0x08
};

inline int CompareChars_14147EB00(const wchar_t* a, const wchar_t* b, U64 n)
{
    for (; n; --n, ++a, ++b)
    {
        if (*a != *b)
            return *a < *b ? -1 : 1;
    }
    return 0;
}

inline int Compare_14147EB00(const WKey_14147EB00& a, const WKey_14147EB00& b)
{
    U64 size = b.nSize >= a.nSize ? a.nSize : b.nSize;
    if (size)
    {
        int result = CompareChars_14147EB00(a.pData, b.pData, size);
        if (result)
            return result;
    }
    return (int)a.nSize - (int)b.nSize;
}

// the anchor's first word is the root; a node's is its parent
struct Node_14147EB00
{
    Node_14147EB00* pParent;                // 0x00
    Node_14147EB00* pRight;                 // 0x08
    Node_14147EB00* pLeft;                  // 0x10
    U64 nFlags;                             // 0x18
    WKey_14147EB00 tKey;                    // 0x20
};

struct InsertPos_14147EB00
{
    Node_14147EB00* pNode;
    Node_14147EB00** ppSlot;
};

struct Tree_14147EB00
{
    Node_14147EB00* pRoot;                  // 0x00
    Node_14147EB00* pFirst;                 // 0x08

    InsertPos_14147EB00 FindInsertPos(const WKey_14147EB00& tKey);
};

// 0x000000014147EB00
InsertPos_14147EB00 Tree_14147EB00::FindInsertPos(const WKey_14147EB00& tKey)
{
    Node_14147EB00* pParent = reinterpret_cast<Node_14147EB00*>(this);
    Node_14147EB00* pNode = pRoot;
    Node_14147EB00* pPrev;
    bool bLess;
    if (!pNode)
        goto Less;
    do
    {
        pParent = pNode;
        bLess = Compare_14147EB00(tKey, pNode->tKey) < 0;
        pNode = bLess ? pNode->pRight : pNode->pLeft;
    } while (pNode);
    if (bLess)
    {
    Less:
        if (pParent == pFirst)
            return { pParent, &pParent->pRight };
        pPrev = (Node_14147EB00*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
        if (Compare_14147EB00(pPrev->tKey, tKey) < 0)
            return { pParent, &pParent->pRight };
        return { pPrev, nullptr };
    }
    pPrev = pParent;
    if (Compare_14147EB00(pPrev->tKey, tKey) < 0)
        return { pParent, &pParent->pLeft };
    return { pPrev, nullptr };
}
