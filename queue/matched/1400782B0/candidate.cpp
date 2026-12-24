struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Callable_1400782B0
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_1400782B0
{
    unsigned long long nWord;
    unsigned long long nCapture;
    ~Function_1400782B0()
    {
        Callable_1400782B0* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_1400782B0*)(nWord & ~1ull) : (Callable_1400782B0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Node_1400782B0
{
    Node_1400782B0* pPrev;                  // 0x00
    Node_1400782B0* pNext;                  // 0x08
    char aKey[0x8];                         // 0x10
    Function_1400782B0 tCallback;           // 0x18
};

struct List_1400782B0
{
    Node_1400782B0* pPrev;                  // 0x00
    Node_1400782B0* pNext;                  // 0x08
    unsigned long long nSize;               // 0x10
};

// Empties the list: unlinks every node at once, then destroys each node's callback and frees the node.
// 0x00000001400782B0
void sub_00000001400782B0(List_1400782B0* pList)
{
    Node_1400782B0* pHead = (Node_1400782B0*)pList;
    Node_1400782B0* pNode = pList->pNext;
    pList->pNext = pHead;
    pList->pPrev = pHead;
    pList->nSize = 0;
    while (pNode != pHead)
    {
        Node_1400782B0* pNext = pNode->pNext;
        pNode->tCallback.~Function_1400782B0();
        sub_0000000140B3AC60()->Free(pNode);
        pNode = pNext;
    }
}
