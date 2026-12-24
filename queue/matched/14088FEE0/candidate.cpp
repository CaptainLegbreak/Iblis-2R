struct Link_14088FEE0
{
    Link_14088FEE0* pNext;                  // 0x00
    Link_14088FEE0* pPrev;                  // 0x08

    void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
    }
    void PushBack(Link_14088FEE0* pHead)
    {
        pPrev = pHead->pPrev;
        pNext = pHead;
        pHead->pPrev = this;
        pPrev->pNext = this;
    }
};

struct Node_14088FEE0 : Link_14088FEE0
{
    void* pData;                            // 0x10
};

struct Allocator_14088FEE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Owner_14088FEE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Release(void* pData);
    void* pUnk08;                           // 0x08
    Allocator_14088FEE0* pAllocator;        // 0x10
};

struct Pool_14088FEE0
{
    Node_14088FEE0* pCurrent;               // 0x00
    Owner_14088FEE0* pOwner;                // 0x08
    Link_14088FEE0 tSpare;                  // 0x10
    int nSpare;                             // 0x20
    char unk0x24[4];
    Link_14088FEE0 aLists[3];               // 0x28
    unsigned int nCurrentList;              // 0x58
    char unk0x5C[4];
    int nCount;                             // 0x60

    void Clear();

    void FreeNode(Node_14088FEE0* pNode)
    {
        Allocator_14088FEE0* pAllocator = pOwner->pAllocator;
        pOwner->Release(pNode->pData);
        pNode->Unlink();
        pNode->pPrev = pNode;
        pNode->pNext = pNode;
        pAllocator->Free(pNode);
        --nCount;
    }
};

// Puts the current node back on its list, then releases and frees every node on the three lists and the spare list.
// 0x000000014088FEE0
void Pool_14088FEE0::Clear()
{
    if (Node_14088FEE0* pNode = pCurrent)
    {
        Link_14088FEE0* pHead = &aLists[nCurrentList];
        pNode->Unlink();
        pNode->PushBack(pHead);
        pCurrent = nullptr;
    }
    for (Link_14088FEE0& tList : aLists)
    {
        Link_14088FEE0* p = tList.pNext;
        Link_14088FEE0* pNext = p->pNext;
        while (p != &tList)
        {
            FreeNode((Node_14088FEE0*)p);
            p = pNext;
            pNext = pNext->pNext;
        }
    }
    Link_14088FEE0* p = tSpare.pNext;
    Link_14088FEE0* pNext = p->pNext;
    while (p != &tSpare)
    {
        FreeNode((Node_14088FEE0*)p);
        p = pNext;
        pNext = pNext->pNext;
    }
    nSpare = 0;
}
