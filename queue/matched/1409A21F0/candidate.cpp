struct _RTL_SRWLOCK { void* Ptr; };

struct Link_00000001409A2310
{
    Link_00000001409A2310* pNext;           // 0x00
    Link_00000001409A2310* pPrev;           // 0x08

    void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pNext = this;
        pPrev = this;
    }

    void PushBack(Link_00000001409A2310* pNode)
    {
        pNode->pPrev = pPrev;
        pNode->pNext = this;
        pPrev = pNode;
        pNode->pPrev->pNext = pNode;
    }

    void Remove()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = this;
        pNext = this;
    }

    Link_00000001409A2310* TakeFirst()
    {
        Link_00000001409A2310* pNode = pNext;
        if (pNode != this)
        {
            pNode->Remove();
            return pNode;
        }
        return nullptr;
    }

    Link_00000001409A2310* PopFront()
    {
        Link_00000001409A2310* pNode = pNext;
        if (pNode == this)
            return nullptr;
        pNode->Unlink();
        return pNode;
    }
};

struct Node_1409A21F0
{
    Link_00000001409A2310 tLink;            // 0x00
    void* pData;                            // 0x10
};

struct Pool_1409A21F0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(Node_1409A21F0* pNode);       // 0x20
};

struct Owner_1409A21F0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Release(void* pData);              // 0x30
    void* p08;                                      // 0x08
    Pool_1409A21F0* pPool;                          // 0x10
};

struct Lists_00000001409A2310
{
    _RTL_SRWLOCK tLock;                     // 0x00
    Owner_1409A21F0* pOwner;                // 0x08
    Link_00000001409A2310 tRetired;         // 0x10
    unsigned int nRetired;                  // 0x20
    char aUnk24[0x28 - 0x24];
    Link_00000001409A2310 aLists[3];        // 0x28
    unsigned int nCurrent;                  // 0x58
    unsigned int nListCount;                // 0x5C
    char aUnk60[0x64 - 0x60];
    int nTotal;                             // 0x64
};

// Advances to the next list, moves its nodes to the end of the retired list, then releases and frees retired nodes
// until at most 8 remain.
// 0x00000001409A21F0
void sub_00000001409A21F0(Lists_00000001409A2310* pThis)
{
    pThis->nCurrent = (pThis->nCurrent + 1) % pThis->nListCount;
    Link_00000001409A2310* pList = &pThis->aLists[pThis->nCurrent];
    unsigned int nRetired = pThis->nRetired;
    while (Link_00000001409A2310* pNode = pList->PopFront())
    {
        pThis->tRetired.PushBack(pNode);
        ++pThis->nRetired;
        nRetired = pThis->nRetired;
    }
    if (nRetired > 8)
    do
    {
        Node_1409A21F0* pNode = (Node_1409A21F0*)pThis->tRetired.TakeFirst();
        Owner_1409A21F0* pOwner = pThis->pOwner;
        Pool_1409A21F0* pPool = pOwner->pPool;
        pOwner->Release(pNode->pData);
        pNode->tLink.Remove();
        pPool->Free(pNode);
        --pThis->nTotal;
        --pThis->nRetired;
    } while (pThis->nRetired > 8);
}
