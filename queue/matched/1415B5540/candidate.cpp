struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct ListNode_1405EABA0
{
    ListNode_1405EABA0* pNext;   // 0x00
    ListNode_1405EABA0* pPrev;   // 0x08
};
struct List_1405EABA0
{
    ListNode_1405EABA0 head;   // 0x00
    unsigned long long nCount;   // 0x10
};
extern List_1405EABA0 g_00000001419F93C8;   // 0x00000001419F93C8

// The compiler's atexit destructor of a global list: empties it and frees every node.
// 0x00000001415B5540
void sub_00000001415B5540()
{
    ListNode_1405EABA0* pNode = g_00000001419F93C8.head.pPrev;
    g_00000001419F93C8.head.pPrev = &g_00000001419F93C8.head;
    g_00000001419F93C8.head.pNext = &g_00000001419F93C8.head;
    g_00000001419F93C8.nCount = 0;
    while (pNode != &g_00000001419F93C8.head)
    {
        ListNode_1405EABA0* pPrev = pNode->pPrev;
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pPrev;
    }
}
