struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0

struct IAllocator_140296930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

struct Node_140296930
{
    void* p00;                              // 0x00
    Node_140296930* pNext;                  // 0x08
};

struct List_140296930
{
    short nCount;                           // 0x00
    char unk0x02[0x06];
    Node_140296930* pHead;                  // 0x08
};

// Frees every node of the list and resets its count.
// 0x0000000140296930
void sub_0000000140296930(List_140296930* pList)
{
    Node_140296930* pNode = pList->pHead;
    while (pNode)
    {
        Node_140296930* pNext = pNode->pNext;
        sub_000000014075F1C0();
        reinterpret_cast<IAllocator_140296930*>((char*)&allocator)->Free(pNode);
        pNode = pNext;
    }
    pList->nCount = 0;
}
