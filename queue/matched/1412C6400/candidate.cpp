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

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_1412C6400
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;            // 0x08
    volatile long nWeaks;           // 0x0C
};
// A shared pointer: the object and its count block.
struct SharedPtr_1412C6400
{
    void* pObject;                  // 0x00
    RefCount_1412C6400* pRep;       // 0x08

    ~SharedPtr_1412C6400()
    {
        if (RefCount_1412C6400* p = pRep)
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
struct MapNode_1412C6400 : RBNode_1407AFBB0
{
    unsigned long long nKey;        // 0x20
    SharedPtr_1412C6400 tValue;     // 0x28
};

struct RBTree_1412C6400
{
    RBNode_1407AFBB0* pRoot;                // 0x00
    RBNode_1407AFBB0* pLeftmost;            // 0x08
    RBNode_1407AFBB0* pRightmost;           // 0x10
    void* unk18;                            // 0x18
    unsigned long long nCount;              // 0x20
};

static inline RBNode_1407AFBB0* Minimum_1412C6400(RBNode_1407AFBB0* pNode)
{
    while (pNode->pLeft)
        pNode = pNode->pLeft;
    return pNode;
}

static inline RBNode_1407AFBB0* Maximum_1412C6400(RBNode_1407AFBB0* pNode)
{
    while (pNode->pRight)
        pNode = pNode->pRight;
    return pNode;
}

// Unlinks pNode from the red-black tree (rebalancing when a black node leaves), destroys and frees it, and returns the node that
// followed it in order.
// 0x00000001412C6400
RBNode_1407AFBB0* sub_00000001412C6400(RBTree_1412C6400* pTree, RBNode_1407AFBB0* pZ)
{
    RBNode_1407AFBB0* pNext = pZ;
    if (pNext->pRight)
    {
        pNext = Minimum_1412C6400(pNext->pRight);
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
                pTree->pLeftmost = Minimum_1412C6400(pX);
        }
        if (pTree->pRightmost == pZ)
        {
            if (!pZ->pLeft)
                pTree->pRightmost = pZ->pParent;
            else
                pTree->pRightmost = Maximum_1412C6400(pX);
        }
    }
    if (pZ->nColor == 1)
        sub_00000001407AFBB0(&pTree->pRoot, pX, pXParent);
    static_cast<MapNode_1412C6400*>(pZ)->tValue.~SharedPtr_1412C6400();
    sub_0000000140B3AC60()->Free(pZ);
    --pTree->nCount;
    return pNext;
}
