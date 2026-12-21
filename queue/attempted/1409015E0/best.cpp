// Ages a three-generation cache: moves every entry of the generation that comes round again onto the eviction list,
// then evicts from the front of that list (releasing each entry's payload through the owner and freeing the node)
// until it holds no more than the limit.

struct ListNode_1409015E0
{
    ListNode_1409015E0* pNext;              // 0x00
    ListNode_1409015E0* pPrev;              // 0x08

    void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = this;
        pNext = this;
    }

    void UnlinkForMove()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pNext = this;
        pPrev = this;
    }
};

struct Entry_1409015E0 : ListNode_1409015E0
{
    void* pPayload;                         // 0x10
};

struct List_1409015E0 : ListNode_1409015E0
{
    void PushBack(ListNode_1409015E0* pNode)
    {
        pNode->pPrev = pPrev;
        pNode->pNext = this;
        pPrev = pNode;
        pNode->pPrev->pNext = pNode;
    }

    Entry_1409015E0* PopFront()
    {
        ListNode_1409015E0* pNode = pNext;
        if (pNode != this)
        {
            pNode->Unlink();
            return static_cast<Entry_1409015E0*>(pNode);
        }
        return nullptr;
    }
};

struct CountedList_1409015E0 : List_1409015E0
{
    unsigned int nCount;                    // 0x10
    char pad14[0x04];

    void Add(ListNode_1409015E0* pNode)
    {
        pNode->UnlinkForMove();
        PushBack(pNode);
        ++nCount;
    }
};

struct NodeAllocator_1409015E0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pNode);
};

struct CacheOwner_1409015E0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Release(void* pPayload);
    char pad08[0x08];
    NodeAllocator_1409015E0* pAllocator;    // 0x10
};

struct Cache_1409015E0
{
    char pad00[0x08];
    CacheOwner_1409015E0* pOwner;           // 0x08
    CountedList_1409015E0 tEvictable;       // 0x10
    List_1409015E0 aGenerations[3];         // 0x28
    unsigned int nGeneration;               // 0x58
    char pad5C[0x04];
    unsigned int nEntries;                  // 0x60
    unsigned int nLimit;                    // 0x64

    void sub_00000001409015E0();
};

// 0x00000001409015E0
void Cache_1409015E0::sub_00000001409015E0()
{
    nGeneration = (nGeneration + 1) % 3;
    List_1409015E0& tAged = aGenerations[nGeneration];
    while (tAged.pNext != &tAged)
        tEvictable.Add(tAged.pNext);
    while (tEvictable.nCount > nLimit)
    {
        Entry_1409015E0* pEntry = tEvictable.PopFront();
        NodeAllocator_1409015E0* pAllocator = pOwner->pAllocator;
        pOwner->Release(pEntry->pPayload);
        pEntry->Unlink();
        pAllocator->Free(pEntry);
        --tEvictable.nCount;
        --nEntries;
    }
}
