// Destructor body: resets the vtable, tears down the member at 0x20, frees three buffers through the allocator, then unlinks every list node.
struct ListNode_140B60170
{
    ListNode_140B60170* pNext;              // 0x00
    ListNode_140B60170* pPrev;              // 0x08
};

struct Allocator_140B60170
{
    virtual void Slot00() = 0;
    virtual void Slot08() = 0;
    virtual void Slot10() = 0;
    virtual void Slot18() = 0;
    virtual void Free(void* pMemory) = 0;   // 0x20
};

struct Object_140B60170
{
    void* pVtable;                          // 0x00
    char aUnk08[0x08];
    ListNode_140B60170 tList;               // 0x10
    void* pBuffer20;                        // 0x20
    void* pBuffer28;                        // 0x28
    void* pBuffer30;                        // 0x30
    Allocator_140B60170* pAllocator;        // 0x38
};

extern void* g_000000014177DDB8[];   // 0x000000014177DDB8

struct Table_140B33880;
void sub_0000000140B33880(Table_140B33880* pTable);   // 0x0000000140B33880

// 0x0000000140B60170
void sub_0000000140B60170(Object_140B60170* pObject)
{
    pObject->pVtable = g_000000014177DDB8;
    sub_0000000140B33880((Table_140B33880*)&pObject->pBuffer20);
    pObject->pAllocator->Free(pObject->pBuffer20);
    pObject->pAllocator->Free(pObject->pBuffer28);
    pObject->pAllocator->Free(pObject->pBuffer30);
    ListNode_140B60170* pHead = &pObject->tList;
    ListNode_140B60170* pNode = pHead->pNext;
    while (pNode != pHead)
    {
        ListNode_140B60170* pNext = pNode->pNext;
        pNode->pNext = pNode;
        pNode->pPrev = pNode;
        pNode = pNext;
    }
    pHead->pPrev = pHead;
    pHead->pNext = pHead;
}
