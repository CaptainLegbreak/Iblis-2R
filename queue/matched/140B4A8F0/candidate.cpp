// Source by chat 2r-fla4 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
struct RBNode_1407AFBB0
{
    RBNode_1407AFBB0* pParent;      // 0x00
    RBNode_1407AFBB0* pLeft;        // 0x08
    RBNode_1407AFBB0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};

void sub_00000001407AFBB0(RBNode_1407AFBB0** ppRoot, RBNode_1407AFBB0* pNode, RBNode_1407AFBB0* pParent);   // 0x00000001407AFBB0

struct Tree_140B4A8F0
{
    RBNode_1407AFBB0* pRoot;        // 0x00
    RBNode_1407AFBB0* pLeftmost;    // 0x08
    RBNode_1407AFBB0* pRightmost;   // 0x10
};

inline RBNode_1407AFBB0* Minimum_140B4A8F0(RBNode_1407AFBB0* pNode)
{
    while (pNode->pLeft)
        pNode = pNode->pLeft;
    return pNode;
}

inline RBNode_1407AFBB0* Maximum_140B4A8F0(RBNode_1407AFBB0* pNode)
{
    while (pNode->pRight)
        pNode = pNode->pRight;
    return pNode;
}

// Unlinks pNode from the tree (SGI-style erase with the root and both extremes kept in the header), rebalancing when
// a black node went; returns the node after it.
// 0x0000000140B4A8F0
RBNode_1407AFBB0* sub_0000000140B4A8F0(Tree_140B4A8F0* pTree, RBNode_1407AFBB0* pNode)
{
    RBNode_1407AFBB0* pNext = pNode;
    if (pNext->pRight)
        pNext = Minimum_140B4A8F0(pNext->pRight);
    else
    {
        RBNode_1407AFBB0* pUp = pNext->pParent;
        while (pNext == pUp->pRight)
        {
            pNext = pUp;
            pUp = pUp->pParent;
        }
        if (pNext->pRight != pUp)
            pNext = pUp;
    }

    RBNode_1407AFBB0* z = pNode;
    RBNode_1407AFBB0* x;
    RBNode_1407AFBB0* x_parent;
    if (z->pLeft && z->pRight)
    {
        RBNode_1407AFBB0* y = pNext;
        x = y->pRight;
        z->pLeft->pParent = y;
        y->pLeft = z->pLeft;
        if (z->pRight != y)
        {
            x_parent = y->pParent;
            if (x)
                x->pParent = y->pParent;
            y->pParent->pLeft = x;
            y->pRight = z->pRight;
            z->pRight->pParent = y;
        }
        else
            x_parent = y;
        if (pTree->pRoot == z)
            pTree->pRoot = y;
        else if (z->pParent->pLeft == z)
            z->pParent->pLeft = y;
        else
            z->pParent->pRight = y;
        y->pParent = z->pParent;
        char nTemp = y->nColor;
        y->nColor = z->nColor;
        z->nColor = nTemp;
    }
    else
    {
        x = z->pLeft ? z->pLeft : z->pRight;
        x_parent = z->pParent;
        if (x)
            x->pParent = x_parent;
        if (pTree->pRoot == z)
            pTree->pRoot = x;
        else if (z->pParent->pLeft == z)
            z->pParent->pLeft = x;
        else
            z->pParent->pRight = x;
        if (pTree->pLeftmost == z)
        {
            if (z->pRight == 0)
                pTree->pLeftmost = z->pParent;
            else
                pTree->pLeftmost = Minimum_140B4A8F0(x);
        }
        if (pTree->pRightmost == z)
        {
            if (z->pLeft == 0)
                pTree->pRightmost = z->pParent;
            else
                pTree->pRightmost = Maximum_140B4A8F0(x);
        }
    }
    if (z->nColor == 1)
        sub_00000001407AFBB0(&pTree->pRoot, x, x_parent);
    pNode->pParent = 0;
    return pNext;
}
