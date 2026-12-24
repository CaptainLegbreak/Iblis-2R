// iblis: eh:sc
// Clears a list of callbacks: unlinks every node from the head, destroys each node's callable and frees the node.
struct Callable_140AA1360
{
    virtual void Destroy(bool bFree) noexcept = 0;
};

union Tagged_00000001409D64F0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_00000001409D64F0(Tagged_00000001409D64F0* pTagged);   // 0x00000001409D64F0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60() noexcept;   // 0x0000000140B3AC60

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_140AA1360
{
    unsigned long long nWord;
    ~Function_140AA1360()
    {
        Callable_140AA1360* pTarget = ((Tagged_00000001409D64F0*)this)->bHeap ? (Callable_140AA1360*)(nWord & ~1ull) : (Callable_140AA1360*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_00000001409D64F0((Tagged_00000001409D64F0*)this);
        }
    }
};

struct Node_140AA1360
{
    Node_140AA1360* pPrev;                  // 0x00
    Node_140AA1360* pNext;                  // 0x08
    unsigned long long nKey;                // 0x10
    Function_140AA1360 tCallback;           // 0x18
};

struct List_140AA1360
{
    Node_140AA1360* pPrev;                  // 0x00
    Node_140AA1360* pNext;                  // 0x08
    unsigned long long nSize;               // 0x10
};

// 0x0000000140AA1360
void sub_0000000140AA1360(List_140AA1360* pList) noexcept
{
    Node_140AA1360* pHead = reinterpret_cast<Node_140AA1360*>(pList);
    Node_140AA1360* pNode = pList->pNext;
    pList->pNext = pHead;
    pList->pPrev = pHead;
    pList->nSize = 0;
    while (pNode != pHead)
    {
        Node_140AA1360* pNext = pNode->pNext;
        pNode->tCallback.~Function_140AA1360();
        sub_0000000140B3AC60()->Free(pNode);
        pNode = pNext;
    }
}

