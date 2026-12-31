struct TreeNode_1400A00B0
{
    TreeNode_1400A00B0* pParent;
    TreeNode_1400A00B0* pLeft;
    TreeNode_1400A00B0* pRight;
    char bIsNil;
};

// Steps a tree iterator back to the previous node.
// 0x00000001400A00B0
static __declspec(noinline) TreeNode_1400A00B0* sub_00000001400A00B0(TreeNode_1400A00B0* pNode)
{
    TreeNode_1400A00B0* pResult;
    if (!pNode->bIsNil && pNode->pParent->pParent == pNode)
    {
        pResult = pNode->pRight;
    }
    else if (pNode->pLeft)
    {
        pResult = pNode->pLeft;
        while (pResult->pRight)
            pResult = pResult->pRight;
    }
    else
    {
        while (pNode == (pResult = pNode->pParent)->pLeft)
            pNode = pResult;
    }
    return pResult;
}

struct Item_140AA1960
{
    char pad00[0x5C];
    unsigned int nMinor;                    // 0x5C
    int nMajor;                             // 0x60
};
// The order of two items: the greater number comes first, then the greater second number.
inline int Compare(const Item_140AA1960* a, const Item_140AA1960* b)
{
    if (a->nMajor != b->nMajor)
        return a->nMajor > b->nMajor ? -1 : 1;
    if (a->nMinor != b->nMinor)
        return a->nMinor > b->nMinor ? -1 : 1;
    return 0;
}
typedef const Item_140AA1960* Key;
inline bool Less(const Key& a, const Key& b) { return Compare(a, b) < 0; }

struct Node_140AA1960
{
    Node_140AA1960* pParent;                // 0x00
    Node_140AA1960* pLeft;                  // 0x08
    Node_140AA1960* pRight;                 // 0x10
    bool bBlack;                            // 0x18
    Key tKey;                               // 0x20
};
struct Place_140AA1960
{
    Node_140AA1960* pNode;                  // 0x00
    Node_140AA1960** ppLink;                // 0x08
};
struct Map_140AA1960
{
    Node_140AA1960* pRoot;                  // 0x00
    Node_140AA1960* pLeftmost;              // 0x08
    Node_140AA1960* pRightmost;             // 0x10

    Place_140AA1960 sub_0000000140AA1960(const Key& tKey);
};
// Where an item goes in the sorted set: the node and the link to hang it from, or no link when it is there.
// 0x0000000140AA1960
Place_140AA1960 Map_140AA1960::sub_0000000140AA1960(const Key& tKey)
{
    Node_140AA1960* pParent = (Node_140AA1960*)this;
    Node_140AA1960* pAt = pRoot;
    bool bLess = true;
    while (pAt)
    {
        pParent = pAt;
        bLess = Less(tKey, pAt->tKey);
        pAt = bLess ? pAt->pLeft : pAt->pRight;
    }
    if (bLess)
    {
        if (pParent == pLeftmost)
            return {pParent, &pParent->pLeft};
        Node_140AA1960* const pBefore = (Node_140AA1960*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
        if (Less(pBefore->tKey, tKey))
            return {pParent, &pParent->pLeft};
        return {pBefore, nullptr};
    }
    if (Less(pParent->tKey, tKey))
        return {pParent, &pParent->pRight};
    return {pParent, nullptr};
}
