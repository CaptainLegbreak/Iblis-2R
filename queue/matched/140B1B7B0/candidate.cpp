struct Node_140B1B7B0
{
    Node_140B1B7B0* pParent;                // 0x00
    Node_140B1B7B0* pLeft;                  // 0x08
    Node_140B1B7B0* pRight;                 // 0x10
    bool bRed;                              // 0x18
};

struct Tree_140B1B7B0
{
    Node_140B1B7B0* pRoot;                  // 0x00
    Node_140B1B7B0* pLeftmost;              // 0x08
    Node_140B1B7B0* pRightmost;             // 0x10
    void* p18;                              // 0x18
    unsigned long long nSize;               // 0x20
};

// Restores the red-black properties of a tree after pNode was inserted red: recolours while the parent and the
// uncle are red, otherwise rotates around the grandparent; the root ends black.
struct RBNode_1400BD060
{
    RBNode_1400BD060* pParent;      // 0x00
    RBNode_1400BD060* pLeft;        // 0x08
    RBNode_1400BD060* pRight;       // 0x10
    bool bBlack;                    // 0x18
};

static inline void RotateLeft_1400BD060(RBNode_1400BD060** ppRoot, RBNode_1400BD060* pNode)
{
    RBNode_1400BD060* pChild = pNode->pRight;
    pNode->pRight = pChild->pLeft;
    if (pChild->pLeft)
        pChild->pLeft->pParent = pNode;
    pChild->pParent = pNode->pParent;
    if (pNode == *ppRoot)
        *ppRoot = pChild;
    else if (pNode == pNode->pParent->pLeft)
        pNode->pParent->pLeft = pChild;
    else
        pNode->pParent->pRight = pChild;
    pChild->pLeft = pNode;
    pNode->pParent = pChild;
}

static inline void RotateRight_1400BD060(RBNode_1400BD060** ppRoot, RBNode_1400BD060* pNode)
{
    RBNode_1400BD060* pChild = pNode->pLeft;
    pNode->pLeft = pChild->pRight;
    if (pChild->pRight)
        pChild->pRight->pParent = pNode;
    pChild->pParent = pNode->pParent;
    if (pNode == *ppRoot)
        *ppRoot = pChild;
    else if (pNode == pNode->pParent->pRight)
        pNode->pParent->pRight = pChild;
    else
        pNode->pParent->pLeft = pChild;
    pChild->pRight = pNode;
    pNode->pParent = pChild;
}

namespace
{
// The verified rebalance, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x00000001400BD060
__declspec(noinline) void sub_00000001400BD060(RBNode_1400BD060** ppRoot, RBNode_1400BD060* pNode)
{
    while (pNode != *ppRoot && !pNode->pParent->bBlack)
    {
        RBNode_1400BD060* pGrand = pNode->pParent->pParent;
        if (pNode->pParent == pGrand->pLeft)
        {
            RBNode_1400BD060* pUncle = pGrand->pRight;
            if (pUncle && !pUncle->bBlack)
            {
                pNode->pParent->bBlack = true;
                pUncle->bBlack = true;
                pGrand->bBlack = false;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pRight)
                {
                    pNode = pNode->pParent;
                    RotateLeft_1400BD060(ppRoot, pNode);
                }
                pNode->pParent->bBlack = true;
                pGrand->bBlack = false;
                RotateRight_1400BD060(ppRoot, pGrand);
            }
        }
        else
        {
            RBNode_1400BD060* pUncle = pGrand->pLeft;
            if (pUncle && !pUncle->bBlack)
            {
                pNode->pParent->bBlack = true;
                pUncle->bBlack = true;
                pGrand->bBlack = false;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pLeft)
                {
                    pNode = pNode->pParent;
                    RotateRight_1400BD060(ppRoot, pNode);
                }
                pNode->pParent->bBlack = true;
                pGrand->bBlack = false;
                RotateLeft_1400BD060(ppRoot, pGrand);
            }
        }
    }
    (*ppRoot)->bBlack = true;
}
}

// Links a new node under pParent through *ppLink (the tree itself stands for "no parent"),
// keeps the leftmost and rightmost pointers current, then rebalances.
// 0x0000000140B1B7B0
Node_140B1B7B0* sub_0000000140B1B7B0(Tree_140B1B7B0* pTree, Node_140B1B7B0* pParent, Node_140B1B7B0** ppLink, Node_140B1B7B0* pNode)
{
    ++pTree->nSize;
    pNode->pParent = pParent;
    pNode->pLeft = 0;
    pNode->pRight = 0;
    pNode->bRed = false;
    if (pParent == (Node_140B1B7B0*)pTree)
    {
        pTree->pRoot = pNode;
        pTree->pLeftmost = pNode;
        pTree->pRightmost = pNode;
    }
    else
    {
        *ppLink = pNode;
        if (pParent == pTree->pLeftmost && ppLink == &pParent->pLeft)
            pTree->pLeftmost = pNode;
        if (pParent == pTree->pRightmost && ppLink == &pParent->pRight)
            pTree->pRightmost = pNode;
    }
    sub_00000001400BD060(reinterpret_cast<RBNode_1400BD060**>(pTree), reinterpret_cast<RBNode_1400BD060*>(pNode));
    return pNode;
}
