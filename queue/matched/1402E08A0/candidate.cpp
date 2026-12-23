struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100

struct IAllocator_1402E08A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

struct Node_1402E08A0
{
    void* p00;                              // 0x00
    Node_1402E08A0* pNext;                  // 0x08
};

struct List_1402E08A0
{
    short nCount;                           // 0x00
    char unk0x02[0x06];
    Node_1402E08A0* pHead;                  // 0x08
};

// Frees every node of the list and resets its count.
// 0x00000001402E08A0
void sub_00000001402E08A0(List_1402E08A0* pList)
{
    Node_1402E08A0* pNode = pList->pHead;
    while (pNode)
    {
        Node_1402E08A0* pNext = pNode->pNext;
        sub_00000001407D0100();
        reinterpret_cast<IAllocator_1402E08A0*>((char*)&allocator)->Free(pNode);
        pNode = pNext;
    }
    pList->nCount = 0;
}
