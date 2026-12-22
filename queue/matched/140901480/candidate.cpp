struct Link_140901480
{
    Link_140901480* pNext;                  // 0x00
    Link_140901480* pPrev;                  // 0x08

    void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
    }
    void PushBack(Link_140901480* pHead)
    {
        pPrev = pHead->pPrev;
        pNext = pHead;
        pHead->pPrev = this;
        pPrev->pNext = this;
    }
};

struct Node_140901480 : Link_140901480
{
    void* pData;                            // 0x10
};

struct Allocator_140901480
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Owner_140901480
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Release(void* pData);
    void* pUnk08;                           // 0x08
    Allocator_140901480* pAllocator;        // 0x10
};

struct Pool_140901480
{
    Node_140901480* pCurrent;               // 0x00
    Owner_140901480* pOwner;                // 0x08
    Link_140901480 tSpare;                  // 0x10
    int nSpare;                             // 0x20
    char unk0x24[4];
    Link_140901480 aLists[3];               // 0x28
    unsigned int nCurrentList;              // 0x58
    char unk0x5C[4];
    int nCount;                             // 0x60

    void Clear();

    void FreeNode(Node_140901480* pNode)
    {
        Allocator_140901480* pAllocator = pOwner->pAllocator;
        pOwner->Release(pNode->pData);
        pNode->Unlink();
        pNode->pPrev = pNode;
        pNode->pNext = pNode;
        pAllocator->Free(pNode);
        --nCount;
    }
};

// Puts the current node back on its list, then releases and frees every node on the three lists and the spare list.
// 0x0000000140901480
void Pool_140901480::Clear()
{
    if (Node_140901480* pNode = pCurrent)
    {
        Link_140901480* pHead = &aLists[nCurrentList];
        pNode->Unlink();
        pNode->PushBack(pHead);
        pCurrent = nullptr;
    }
    for (Link_140901480& tList : aLists)
    {
        Link_140901480* p = tList.pNext;
        Link_140901480* pNext = p->pNext;
        while (p != &tList)
        {
            FreeNode((Node_140901480*)p);
            p = pNext;
            pNext = pNext->pNext;
        }
    }
    Link_140901480* p = tSpare.pNext;
    Link_140901480* pNext = p->pNext;
    while (p != &tSpare)
    {
        FreeNode((Node_140901480*)p);
        p = pNext;
        pNext = pNext->pNext;
    }
    nSpare = 0;
}
