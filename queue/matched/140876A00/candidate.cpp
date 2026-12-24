struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RBNode_140876CA0
{
    RBNode_140876CA0* pParent;      // 0x00
    RBNode_140876CA0* pLeft;        // 0x08
    RBNode_140876CA0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};
void sub_0000000140876CA0(void* pTree, RBNode_140876CA0* pNode, RBNode_140876CA0* pParent);   // 0x0000000140876CA0

struct RBTree_140876A00
{
    RBNode_140876CA0* pRoot;                // 0x00
    RBNode_140876CA0* pLeftmost;            // 0x08
    RBNode_140876CA0* pRightmost;           // 0x10
    void* unk18;                            // 0x18
    unsigned long long nCount;              // 0x20
};
struct Node_140876E90;
extern Node_140876E90* g_0000000141C1DA30;   // 0x0000000141C1DA30

struct Shared_14011F490;
void sub_000000014011F490(Shared_14011F490** ppObject);   // 0x000000014011F490

// A counted pointer to the object the entry stands for.
struct SharedPtr_140876A00
{
    Shared_14011F490* p;
    ~SharedPtr_140876A00() { sub_000000014011F490(&p); }
};

// A string with a buffer inside it; the capacity's high bit marks the inline buffer.
struct String_140876A00
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0xA8];                     // 0x18

    ~String_140876A00()
    {
        if (!bLocal)
        {
            char* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Entry_140876A00
{
    String_140876A00 tName;                 // 0x00
    SharedPtr_140876A00 tObject;            // 0xC0
};

struct Node_140876A00 : RBNode_140876CA0
{
    Entry_140876A00 tEntry;                 // 0x20
};

static inline RBNode_140876CA0* Minimum_140876A00(RBNode_140876CA0* pNode)
{
    while (pNode->pLeft)
        pNode = pNode->pLeft;
    return pNode;
}

static inline RBNode_140876CA0* Maximum_140876A00(RBNode_140876CA0* pNode)
{
    while (pNode->pRight)
        pNode = pNode->pRight;
    return pNode;
}

// Unlinks a node from the global name map (rebalancing when a black node leaves), destroys it and returns the node that
// followed it in order.
// 0x0000000140876A00
RBNode_140876CA0* sub_0000000140876A00(void* pUnused, RBNode_140876CA0* pZ)
{
    RBTree_140876A00* const pTree = &(*(RBTree_140876A00*)&g_0000000141C1DA30);
    RBNode_140876CA0* pNext = pZ;
    if (pNext->pRight)
    {
        pNext = Minimum_140876A00(pNext->pRight);
    }
    else
    {
        RBNode_140876CA0* pUp = pNext->pParent;
        while (pNext == pUp->pRight)
        {
            pNext = pUp;
            pUp = pUp->pParent;
        }
        if (pNext->pRight != pUp)
            pNext = pUp;
    }

    RBNode_140876CA0* pX;
    RBNode_140876CA0* pXParent;
    if (pZ->pLeft && pZ->pRight)
    {
        RBNode_140876CA0* pY = pNext;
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
                pTree->pLeftmost = Minimum_140876A00(pX);
        }
        if (pTree->pRightmost == pZ)
        {
            if (!pZ->pLeft)
                pTree->pRightmost = pZ->pParent;
            else
                pTree->pRightmost = Maximum_140876A00(pX);
        }
    }
    if (pZ->nColor == 1)
        sub_0000000140876CA0((void*)&pTree->pRoot, pX, pXParent);
    ((Node_140876A00*)pZ)->tEntry.~Entry_140876A00();
    sub_0000000140B3AC60()->Free(pZ);
    --pTree->nCount;
    return pNext;
}
