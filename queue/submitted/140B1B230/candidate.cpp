// iblis: eh:sc
// Clears a list of callbacks: unlinks every node from the head, destroys each node's callable and frees the node.
struct Callable_140B1B230
{
    virtual void Destroy(bool bFree) noexcept = 0;
};

union Tagged_0000000140A491E0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_0000000140A491E0(Tagged_0000000140A491E0* pTagged);   // 0x0000000140A491E0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0() noexcept;   // 0x0000000140BB4BD0

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_140B1B230
{
    unsigned long long nWord;
    ~Function_140B1B230()
    {
        Callable_140B1B230* pTarget = ((Tagged_0000000140A491E0*)this)->bHeap ? (Callable_140B1B230*)(nWord & ~1ull) : (Callable_140B1B230*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_0000000140A491E0((Tagged_0000000140A491E0*)this);
        }
    }
};

struct Node_140B1B230
{
    Node_140B1B230* pPrev;                  // 0x00
    Node_140B1B230* pNext;                  // 0x08
    unsigned long long nKey;                // 0x10
    Function_140B1B230 tCallback;           // 0x18
};

struct List_140B1B230
{
    Node_140B1B230* pPrev;                  // 0x00
    Node_140B1B230* pNext;                  // 0x08
    unsigned long long nSize;               // 0x10
};

// 0x0000000140B1B230
void sub_0000000140B1B230(List_140B1B230* pList) noexcept
{
    Node_140B1B230* pHead = reinterpret_cast<Node_140B1B230*>(pList);
    Node_140B1B230* pNode = pList->pNext;
    pList->pNext = pHead;
    pList->pPrev = pHead;
    pList->nSize = 0;
    while (pNode != pHead)
    {
        Node_140B1B230* pNext = pNode->pNext;
        pNode->tCallback.~Function_140B1B230();
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pNext;
    }
}

