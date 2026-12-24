// Finds where a key would go in a red-black tree of object pointers ordered by (+0x60 signed, +0x5C unsigned),
// highest first: returns the parent and the child slot to hang a new node on, or the node already holding an equal
// key with no slot.

struct Object_140AA1960
{
    char pad00[0x5C];
    unsigned int nMinor;    // 0x5C
    int nMajor;             // 0x60
};

inline int Compare_140AA1960(const Object_140AA1960* pA, const Object_140AA1960* pB)
{
    if (pA->nMajor != pB->nMajor)
        return pA->nMajor > pB->nMajor ? -1 : 1;
    if (pA->nMinor != pB->nMinor)
        return pA->nMinor > pB->nMinor ? -1 : 1;
    return 0;
}

struct TreeNode_1400A00B0;
TreeNode_1400A00B0* sub_00000001400A00B0(TreeNode_1400A00B0* pNode);   // 0x00000001400A00B0

struct Node_140AA1960
{
    Node_140AA1960* pParent;        // 0x00
    Node_140AA1960* pLeft;          // 0x08
    Node_140AA1960* pRight;         // 0x10
    bool bBlack;                    // 0x18
    Object_140AA1960* pKey;         // 0x20
};

struct InsertPos_140AA1960
{
    Node_140AA1960* pNode;
    Node_140AA1960** ppSlot;
};

struct Tree_140AA1960
{
    Node_140AA1960* pRoot;          // 0x00
    Node_140AA1960* pLeftmost;      // 0x08
    Node_140AA1960* pRightmost;     // 0x10

    InsertPos_140AA1960 FindInsertPos(Object_140AA1960* const* ppKey);
};

// 0x0000000140AA1960
InsertPos_140AA1960 Tree_140AA1960::FindInsertPos(Object_140AA1960* const* ppKey)
{
    InsertPos_140AA1960 tResult;
    Node_140AA1960* pParent = (Node_140AA1960*)this;
    Node_140AA1960* pNode = pRoot;
    bool bLess = true;
    while (pNode)
    {
        pParent = pNode;
        bLess = Compare_140AA1960(*ppKey, pNode->pKey) < 0;
        pNode = bLess ? pNode->pLeft : pNode->pRight;
    }
    Node_140AA1960* pPrev = pParent;
    if (bLess)
    {
        if (pParent == pLeftmost)
        {
            tResult.pNode = pParent;
            tResult.ppSlot = &pParent->pLeft;
            return tResult;
        }
        pPrev = (Node_140AA1960*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
        if (Compare_140AA1960(pPrev->pKey, *ppKey) < 0)
        {
            tResult.pNode = pParent;
            tResult.ppSlot = &pParent->pLeft;
            return tResult;
        }
    }
    else if (Compare_140AA1960(pPrev->pKey, *ppKey) < 0)
    {
        tResult.pNode = pParent;
        tResult.ppSlot = &pParent->pRight;
        return tResult;
    }
    tResult.pNode = pPrev;
    tResult.ppSlot = nullptr;
    return tResult;
}
