struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RBNode_1408E80D0
{
    RBNode_1408E80D0* pParent;      // 0x00
    RBNode_1408E80D0* pLeft;        // 0x08
    RBNode_1408E80D0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};
void sub_00000001408E80D0(RBNode_1408E80D0** ppRoot, RBNode_1408E80D0* pNode, RBNode_1408E80D0* pParent);   // 0x00000001408E80D0

struct RBTree_1408E7E30
{
    RBNode_1408E80D0* pRoot;                // 0x00
    RBNode_1408E80D0* pLeftmost;            // 0x08
    RBNode_1408E80D0* pRightmost;           // 0x10
    void* unk18;                            // 0x18
    unsigned long long nCount;              // 0x20
};
struct Node_1408E82C0;
extern Node_1408E82C0* g_0000000141D0CC00;   // 0x0000000141D0CC00

struct Shared_140144890;
void sub_0000000140144890(Shared_140144890** ppObject);   // 0x0000000140144890

// A counted pointer to the object the entry stands for.
struct SharedPtr_1408E7E30
{
    Shared_140144890* p;
    ~SharedPtr_1408E7E30() { sub_0000000140144890(&p); }
};

// A string with a buffer inside it; the capacity's high bit marks the inline buffer.
struct String_1408E7E30
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0xA8];                     // 0x18

    ~String_1408E7E30()
    {
        if (!bLocal)
        {
            char* const pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Entry_1408E7E30
{
    String_1408E7E30 tName;                 // 0x00
    SharedPtr_1408E7E30 tObject;            // 0xC0
};

struct Node_1408E7E30 : RBNode_1408E80D0
{
    Entry_1408E7E30 tEntry;                 // 0x20
};

static inline RBNode_1408E80D0* Minimum_1408E7E30(RBNode_1408E80D0* pNode)
{
    while (pNode->pLeft)
        pNode = pNode->pLeft;
    return pNode;
}

static inline RBNode_1408E80D0* Maximum_1408E7E30(RBNode_1408E80D0* pNode)
{
    while (pNode->pRight)
        pNode = pNode->pRight;
    return pNode;
}

// Unlinks a node from the global name map (rebalancing when a black node leaves), destroys it and returns the node that
// followed it in order.
// 0x00000001408E7E30
RBNode_1408E80D0* sub_00000001408E7E30(void* pUnused, RBNode_1408E80D0* pZ)
{
    RBTree_1408E7E30* const pTree = &(*(RBTree_1408E7E30*)&g_0000000141D0CC00);
    RBNode_1408E80D0* pNext = pZ;
    if (pNext->pRight)
    {
        pNext = Minimum_1408E7E30(pNext->pRight);
    }
    else
    {
        RBNode_1408E80D0* pUp = pNext->pParent;
        while (pNext == pUp->pRight)
        {
            pNext = pUp;
            pUp = pUp->pParent;
        }
        if (pNext->pRight != pUp)
            pNext = pUp;
    }

    RBNode_1408E80D0* pX;
    RBNode_1408E80D0* pXParent;
    if (pZ->pLeft && pZ->pRight)
    {
        RBNode_1408E80D0* pY = pNext;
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
                pTree->pLeftmost = Minimum_1408E7E30(pX);
        }
        if (pTree->pRightmost == pZ)
        {
            if (!pZ->pLeft)
                pTree->pRightmost = pZ->pParent;
            else
                pTree->pRightmost = Maximum_1408E7E30(pX);
        }
    }
    if (pZ->nColor == 1)
        sub_00000001408E80D0(&pTree->pRoot, pX, pXParent);
    ((Node_1408E7E30*)pZ)->tEntry.~Entry_1408E7E30();
    sub_0000000140BB4BD0()->Free(pZ);
    --pTree->nCount;
    return pNext;
}
