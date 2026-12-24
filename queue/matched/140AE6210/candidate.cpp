// Destructor body: resets the vtable, tears down the member at 0x20, frees three buffers through the allocator, then unlinks every list node.
struct ListNode_140AE6210
{
    ListNode_140AE6210* pNext;              // 0x00
    ListNode_140AE6210* pPrev;              // 0x08
};

struct Allocator_140AE6210
{
    virtual void Slot00() = 0;
    virtual void Slot08() = 0;
    virtual void Slot10() = 0;
    virtual void Slot18() = 0;
    virtual void Free(void* pMemory) = 0;   // 0x20
};

struct Object_140AE6210
{
    void* pVtable;                          // 0x00
    char aUnk08[0x08];
    ListNode_140AE6210 tList;               // 0x10
    void* pBuffer20;                        // 0x20
    void* pBuffer28;                        // 0x28
    void* pBuffer30;                        // 0x30
    Allocator_140AE6210* pAllocator;        // 0x38
};

extern void* g_0000000141690AD8[];   // 0x0000000141690AD8

struct Table_140AB98C0;
void sub_0000000140AB98C0(Table_140AB98C0* pTable);   // 0x0000000140AB98C0

// 0x0000000140AE6210
void sub_0000000140AE6210(Object_140AE6210* pObject)
{
    pObject->pVtable = g_0000000141690AD8;
    sub_0000000140AB98C0((Table_140AB98C0*)&pObject->pBuffer20);
    pObject->pAllocator->Free(pObject->pBuffer20);
    pObject->pAllocator->Free(pObject->pBuffer28);
    pObject->pAllocator->Free(pObject->pBuffer30);
    ListNode_140AE6210* pHead = &pObject->tList;
    ListNode_140AE6210* pNode = pHead->pNext;
    while (pNode != pHead)
    {
        ListNode_140AE6210* pNext = pNode->pNext;
        pNode->pNext = pNode;
        pNode->pPrev = pNode;
        pNode = pNext;
    }
    pHead->pPrev = pHead;
    pHead->pNext = pHead;
}
