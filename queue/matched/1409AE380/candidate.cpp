struct IAllocator_1409AE380
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

// A list head destroyed out of line by 0x14088B2C0.
struct List_1409AE380
{
    List_1409AE380* pNext;                  // 0x00
    List_1409AE380* pPrev;                  // 0x08

    ~List_1409AE380();   // 0x000000014088B2C0
};

// A list head whose destructor unlinks every node (inlined).
struct InlineList_1409AE380
{
    InlineList_1409AE380* pNext;            // 0x00
    InlineList_1409AE380* pPrev;            // 0x08

    ~InlineList_1409AE380()
    {
        InlineList_1409AE380* pNode = pNext;
        while (pNode != this)
        {
            InlineList_1409AE380* pNodeNext = pNode->pNext;
            pNode->pNext = pNode;
            pNode->pPrev = pNode;
            pNode = pNodeNext;
        }
        pPrev = this;
        pNext = this;
    }
};

struct Object_1409AE380
{
    char pad00[0x10];
    InlineList_1409AE380 tList;             // 0x10
    char pad20[0x08];
    List_1409AE380 aLists[3];               // 0x28
};

// Destroys an object (its three lists from last to first, then the list at 0x10) and frees it through the given
// allocator.
// 0x00000001409AE380
void sub_00000001409AE380(IAllocator_1409AE380* pAllocator, Object_1409AE380* pObject)
{
    if (!pObject)
        return;
    pObject->~Object_1409AE380();
    pAllocator->Free(pObject);
}
