struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RBNode_1407AFBB0
{
    RBNode_1407AFBB0* pParent;      // 0x00
    RBNode_1407AFBB0* pLeft;        // 0x08
    RBNode_1407AFBB0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};
void sub_00000001407AFBB0(RBNode_1407AFBB0** ppRoot, RBNode_1407AFBB0* pNode, RBNode_1407AFBB0* pParent);   // 0x00000001407AFBB0
struct Outer_141472710;
void sub_0000000141472710(Outer_141472710* pObject);   // 0x0000000141472710
// iblis: differs destructor; called as a plain function through this address

struct RBTree_1414735C0
{
    RBNode_1407AFBB0* pRoot;                // 0x00
    RBNode_1407AFBB0* pLeftmost;            // 0x08
    RBNode_1407AFBB0* pRightmost;           // 0x10
    void* unk18;                            // 0x18
    unsigned long long nCount;              // 0x20
};

static inline RBNode_1407AFBB0* Minimum_1414735C0(RBNode_1407AFBB0* pNode)
{
    while (pNode->pLeft)
        pNode = pNode->pLeft;
    return pNode;
}

static inline RBNode_1407AFBB0* Maximum_1414735C0(RBNode_1407AFBB0* pNode)
{
    while (pNode->pRight)
        pNode = pNode->pRight;
    return pNode;
}

// Unlinks pNode from the red-black tree (rebalancing when a black node leaves), destroys its value, frees it and returns the node that
// followed it in order.
// 0x00000001414735C0
RBNode_1407AFBB0* sub_00000001414735C0(RBTree_1414735C0* pTree, RBNode_1407AFBB0* pZ)
{
    RBNode_1407AFBB0* pNext = pZ;
    if (pNext->pRight)
    {
        pNext = Minimum_1414735C0(pNext->pRight);
    }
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

    RBNode_1407AFBB0* pX;
    RBNode_1407AFBB0* pXParent;
    if (pZ->pLeft && pZ->pRight)
    {
        RBNode_1407AFBB0* pY = pNext;
        pX = pY->pRight;
        pZ->pLeft->pParent = pY;
        pY->pLeft = pZ->pLeft;
        if (pZ->pRight != pY)
        {
            pXParent = pY->pParent;
            if (pX)
                pX->pParent = pY->pParent;
            pY->pParent->pLeft = pX;
            pY->pRight = pZ->pRight;
            pZ->pRight->pParent = pY;
        }
        else
        {
            pXParent = pY;
        }
        if (pTree->pRoot == pZ)
            pTree->pRoot = pY;
        else if (pZ->pParent->pLeft == pZ)
            pZ->pParent->pLeft = pY;
        else
            pZ->pParent->pRight = pY;
        pY->pParent = pZ->pParent;
        char nColor = pY->nColor;
        pY->nColor = pZ->nColor;
        pZ->nColor = nColor;
    }
    else
    {
        pX = pZ->pLeft ? pZ->pLeft : pZ->pRight;
        pXParent = pZ->pParent;
        if (pX)
            pX->pParent = pXParent;
        if (pTree->pRoot == pZ)
            pTree->pRoot = pX;
        else if (pZ->pParent->pLeft == pZ)
            pZ->pParent->pLeft = pX;
        else
            pZ->pParent->pRight = pX;
        if (pTree->pLeftmost == pZ)
        {
            if (!pZ->pRight)
                pTree->pLeftmost = pZ->pParent;
            else
                pTree->pLeftmost = Minimum_1414735C0(pX);
        }
        if (pTree->pRightmost == pZ)
        {
            if (!pZ->pLeft)
                pTree->pRightmost = pZ->pParent;
            else
                pTree->pRightmost = Maximum_1414735C0(pX);
        }
    }
    if (pZ->nColor == 1)
        sub_00000001407AFBB0(&pTree->pRoot, pX, pXParent);
    sub_0000000141472710((Outer_141472710*)((char*)pZ + 0x20));
    sub_0000000140B3AC60()->Free(pZ);
    --pTree->nCount;
    return pNext;
}
