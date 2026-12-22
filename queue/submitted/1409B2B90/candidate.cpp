// Ported by tools/clone_port.py from the verified 0x0000000141147DC0 (sub_0000000141147DC0): the same code once relocations are masked.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RBNode_140820CD0
{
    RBNode_140820CD0* pParent;      // 0x00
    RBNode_140820CD0* pLeft;        // 0x08
    RBNode_140820CD0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};
void sub_0000000140820CD0(RBNode_140820CD0** ppRoot, RBNode_140820CD0* pNode, RBNode_140820CD0* pParent);   // 0x0000000140820CD0
struct Object_1409B4C60;
void sub_00000001409B4C60(Object_1409B4C60* pObject);   // 0x00000001409B4C60
// iblis: differs it is Object_1409B4C60's out-of-line destructor, called here on the object

struct RBTree_141147DC0
{
    RBNode_140820CD0* pRoot;                // 0x00
    RBNode_140820CD0* pLeftmost;            // 0x08
    RBNode_140820CD0* pRightmost;           // 0x10
    void* unk18;                            // 0x18
    unsigned long long nCount;              // 0x20
};

static inline RBNode_140820CD0* Minimum_141147DC0(RBNode_140820CD0* pNode)
{
    while (pNode->pLeft)
        pNode = pNode->pLeft;
    return pNode;
}

static inline RBNode_140820CD0* Maximum_141147DC0(RBNode_140820CD0* pNode)
{
    while (pNode->pRight)
        pNode = pNode->pRight;
    return pNode;
}

// Unlinks pNode from the red-black tree (rebalancing when a black node leaves), destroys its value, frees it and returns the node that
// followed it in order.
// 0x00000001409B2B90
RBNode_140820CD0* sub_00000001409B2B90(RBTree_141147DC0* pTree, RBNode_140820CD0* pZ)
{
    RBNode_140820CD0* pNext = pZ;
    if (pNext->pRight)
    {
        pNext = Minimum_141147DC0(pNext->pRight);
    }
    else
    {
        RBNode_140820CD0* pUp = pNext->pParent;
        while (pNext == pUp->pRight)
        {
            pNext = pUp;
            pUp = pUp->pParent;
        }
        if (pNext->pRight != pUp)
            pNext = pUp;
    }

    RBNode_140820CD0* pX;
    RBNode_140820CD0* pXParent;
    if (pZ->pLeft && pZ->pRight)
    {
        RBNode_140820CD0* pY = pNext;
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
                pTree->pLeftmost = Minimum_141147DC0(pX);
        }
        if (pTree->pRightmost == pZ)
        {
            if (!pZ->pLeft)
                pTree->pRightmost = pZ->pParent;
            else
                pTree->pRightmost = Maximum_141147DC0(pX);
        }
    }
    if (pZ->nColor == 1)
        sub_0000000140820CD0(&pTree->pRoot, pX, pXParent);
    sub_00000001409B4C60((Object_1409B4C60*)((char*)pZ + 0x28));
    sub_0000000140BB4BD0()->Free(pZ);
    --pTree->nCount;
    return pNext;
}
