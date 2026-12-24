struct IAllocator_14093B730
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

// A list head destroyed out of line by 0x140819EC0.
struct List_14093B730
{
    List_14093B730* pNext;                  // 0x00
    List_14093B730* pPrev;                  // 0x08

    ~List_14093B730();   // 0x0000000140819EC0
};

// A list head whose destructor unlinks every node (inlined).
struct InlineList_14093B730
{
    InlineList_14093B730* pNext;            // 0x00
    InlineList_14093B730* pPrev;            // 0x08

    ~InlineList_14093B730()
    {
        InlineList_14093B730* pNode = pNext;
        while (pNode != this)
        {
            InlineList_14093B730* pNodeNext = pNode->pNext;
            pNode->pNext = pNode;
            pNode->pPrev = pNode;
            pNode = pNodeNext;
        }
        pPrev = this;
        pNext = this;
    }
};

struct Object_14093B730
{
    char pad00[0x10];
    InlineList_14093B730 tList;             // 0x10
    char pad20[0x08];
    List_14093B730 aLists[3];               // 0x28
};

// Destroys an object (its three lists from last to first, then the list at 0x10) and frees it through the given
// allocator.
// 0x000000014093B730
void sub_000000014093B730(IAllocator_14093B730* pAllocator, Object_14093B730* pObject)
{
    if (!pObject)
        return;
    pObject->~Object_14093B730();
    pAllocator->Free(pObject);
}
