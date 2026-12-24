struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct ListNode_14057C000
{
    ListNode_14057C000* pNext;   // 0x00
    ListNode_14057C000* pPrev;   // 0x08
};
struct List_14057C000
{
    ListNode_14057C000 head;   // 0x00
    unsigned long long nCount;   // 0x10
};
extern List_14057C000 g_0000000141914C78;   // 0x0000000141914C78

// The compiler's atexit destructor of a global list: empties it and frees every node.
// 0x0000000141526DC0
void sub_0000000141526DC0()
{
    ListNode_14057C000* pNode = g_0000000141914C78.head.pPrev;
    g_0000000141914C78.head.pPrev = &g_0000000141914C78.head;
    g_0000000141914C78.head.pNext = &g_0000000141914C78.head;
    g_0000000141914C78.nCount = 0;
    while (pNode != &g_0000000141914C78.head)
    {
        ListNode_14057C000* pPrev = pNode->pPrev;
        sub_0000000140B3AC60()->Free(pNode);
        pNode = pPrev;
    }
}
