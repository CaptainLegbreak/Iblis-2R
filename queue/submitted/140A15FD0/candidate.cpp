struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Node_140A15FD0
{
    Node_140A15FD0* pNext;                  // 0x00
    Node_140A15FD0* pPrev;                  // 0x08

    void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = this;
        pNext = this;
    }
};

struct Context_140A15FD0
{
    char pad0x00[0x10];
    IAllocator* pAllocator;                 // 0x10
};

struct Owner_140A15FD0
{
    Context_140A15FD0* pContext;            // 0x00
};

void sub_0000000140A16060(Owner_140A15FD0* pThis, Node_140A15FD0* pNode);   // 0x0000000140A16060

// Destroys every node of the list, unlinking each and returning it to the context's allocator.
// 0x0000000140A15FD0
void sub_0000000140A15FD0(Owner_140A15FD0* pThis, Node_140A15FD0* pHead)
{
    Node_140A15FD0* pNode = pHead->pNext;
    IAllocator* pAllocator = pThis->pContext->pAllocator;
    Node_140A15FD0* pNext = pNode->pNext;
    while (pNode != pHead)
    {
        sub_0000000140A16060(pThis, pNode);
        if (pNode)
        {
            pNode->Unlink();
            pAllocator->Free(pNode);
        }
        pNode = pNext;
        pNext = pNext->pNext;
    }
}
