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

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_14134D970
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;            // 0x08
    volatile long nWeaks;           // 0x0C
};
// A shared pointer: the object and its count block.
struct SharedPtr_14134D970
{
    void* pObject;                  // 0x00
    RefCount_14134D970* pRep;       // 0x08

    ~SharedPtr_14134D970()
    {
        if (RefCount_14134D970* p = pRep)
        {
            if (_InterlockedExchangeAdd(&p->nUses, -1) == 1)
            {
                p->Destroy();
                long n = _InterlockedExchangeAdd(&p->nWeaks, -1);
                if (n - 1 == 0)
                    p->DeleteThis();
            }
        }
    }
};
struct MapNode_14134D970 : RBNode_140820CD0
{
    unsigned long long nKey;        // 0x20
    SharedPtr_14134D970 tValue;     // 0x28
};

struct RBTree_14134D970
{
    RBNode_140820CD0* pRoot;                // 0x00
    RBNode_140820CD0* pLeftmost;            // 0x08
    RBNode_140820CD0* pRightmost;           // 0x10
    void* unk18;                            // 0x18
    unsigned long long nCount;              // 0x20
};

static inline RBNode_140820CD0* Minimum_14134D970(RBNode_140820CD0* pNode)
{
    while (pNode->pLeft)
        pNode = pNode->pLeft;
    return pNode;
}

static inline RBNode_140820CD0* Maximum_14134D970(RBNode_140820CD0* pNode)
{
    while (pNode->pRight)
        pNode = pNode->pRight;
    return pNode;
}

// Unlinks pNode from the red-black tree (rebalancing when a black node leaves), destroys and frees it, and returns the node that
// followed it in order.
// 0x000000014134D970
RBNode_140820CD0* sub_000000014134D970(RBTree_14134D970* pTree, RBNode_140820CD0* pZ)
{
    RBNode_140820CD0* pNext = pZ;
    if (pNext->pRight)
    {
        pNext = Minimum_14134D970(pNext->pRight);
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
                pTree->pLeftmost = Minimum_14134D970(pX);
        }
        if (pTree->pRightmost == pZ)
        {
            if (!pZ->pLeft)
                pTree->pRightmost = pZ->pParent;
            else
                pTree->pRightmost = Maximum_14134D970(pX);
        }
    }
    if (pZ->nColor == 1)
        sub_0000000140820CD0(&pTree->pRoot, pX, pXParent);
    static_cast<MapNode_14134D970*>(pZ)->tValue.~SharedPtr_14134D970();
    sub_0000000140BB4BD0()->Free(pZ);
    --pTree->nCount;
    return pNext;
}
