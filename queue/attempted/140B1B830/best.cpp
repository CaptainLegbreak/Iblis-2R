// Finds where a key would go in a red-black tree of object pointers ordered by (+0x60 signed, +0x5C unsigned),
// highest first: returns the parent and the child slot to hang a new node on, or the node already holding an equal
// key with no slot.

struct Object_140B1B830
{
    char pad00[0x5C];
    unsigned int nMinor;    // 0x5C
    int nMajor;             // 0x60
};

inline int Compare_140B1B830(const Object_140B1B830* pA, const Object_140B1B830* pB)
{
    if (pA->nMajor != pB->nMajor)
        return pA->nMajor > pB->nMajor ? -1 : 1;
    if (pA->nMinor != pB->nMinor)
        return pA->nMinor > pB->nMinor ? -1 : 1;
    return 0;
}

struct TreeNode_1400B0EC0;
TreeNode_1400B0EC0* sub_00000001400B0EC0(TreeNode_1400B0EC0* pNode);   // 0x00000001400B0EC0

struct Node_140B1B830
{
    Node_140B1B830* pParent;        // 0x00
    Node_140B1B830* pLeft;          // 0x08
    Node_140B1B830* pRight;         // 0x10
    bool bBlack;                    // 0x18
    Object_140B1B830* pKey;         // 0x20
};

struct InsertPos_140B1B830
{
    Node_140B1B830* pNode;
    Node_140B1B830** ppSlot;
};

struct Tree_140B1B830
{
    Node_140B1B830* pRoot;          // 0x00
    Node_140B1B830* pLeftmost;      // 0x08
    Node_140B1B830* pRightmost;     // 0x10

    InsertPos_140B1B830 FindInsertPos(Object_140B1B830* const* ppKey);
};

// 0x0000000140B1B830
InsertPos_140B1B830 Tree_140B1B830::FindInsertPos(Object_140B1B830* const* ppKey)
{
    InsertPos_140B1B830 tResult;
    Node_140B1B830* pParent = (Node_140B1B830*)this;
    Node_140B1B830* pNode = pRoot;
    bool bLess = true;
    while (pNode)
    {
        pParent = pNode;
        bLess = Compare_140B1B830(*ppKey, pNode->pKey) < 0;
        pNode = bLess ? pNode->pLeft : pNode->pRight;
    }
    Node_140B1B830* pPrev = pParent;
    if (bLess)
    {
        if (pParent == pLeftmost)
        {
            tResult.pNode = pParent;
            tResult.ppSlot = &pParent->pLeft;
            return tResult;
        }
        pPrev = (Node_140B1B830*)sub_00000001400B0EC0((TreeNode_1400B0EC0*)pParent);
        if (Compare_140B1B830(pPrev->pKey, *ppKey) < 0)
        {
            tResult.pNode = pParent;
            tResult.ppSlot = &pParent->pLeft;
            return tResult;
        }
    }
    else if (Compare_140B1B830(pPrev->pKey, *ppKey) < 0)
    {
        tResult.pNode = pParent;
        tResult.ppSlot = &pParent->pRight;
        return tResult;
    }
    tResult.pNode = pPrev;
    tResult.ppSlot = nullptr;
    return tResult;
}
