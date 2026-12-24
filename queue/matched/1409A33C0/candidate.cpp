struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Node_1409A33C0
{
    Node_1409A33C0* pNext;                  // 0x00
    Node_1409A33C0* pPrev;                  // 0x08

    void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = this;
        pNext = this;
    }
};

struct Context_1409A33C0
{
    char pad0x00[0x10];
    IAllocator* pAllocator;                 // 0x10
};

struct Owner_1409A33C0
{
    Context_1409A33C0* pContext;            // 0x00
};

void sub_00000001409A3450(Owner_1409A33C0* pThis, Node_1409A33C0* pNode);   // 0x00000001409A3450

// Destroys every node of the list, unlinking each and returning it to the context's allocator.
// 0x00000001409A33C0
void sub_00000001409A33C0(Owner_1409A33C0* pThis, Node_1409A33C0* pHead)
{
    Node_1409A33C0* pNode = pHead->pNext;
    IAllocator* pAllocator = pThis->pContext->pAllocator;
    Node_1409A33C0* pNext = pNode->pNext;
    while (pNode != pHead)
    {
        sub_00000001409A3450(pThis, pNode);
        if (pNode)
        {
            pNode->Unlink();
            pAllocator->Free(pNode);
        }
        pNode = pNext;
        pNext = pNext->pNext;
    }
}
