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

void sub_00000001400BD060(Tree_140B1B7B0* pTree, Node_140B1B7B0* pNode);   // 0x00000001400BD060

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
    sub_00000001400BD060(pTree, pNode);
    return pNode;
}
