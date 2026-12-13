struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Callable_140087070
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_140087070
{
    unsigned long long nWord;
    unsigned long long nCapture;
    ~Function_140087070()
    {
        Callable_140087070* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_140087070*)(nWord & ~1ull) : (Callable_140087070*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Node_140087070
{
    Node_140087070* pPrev;                  // 0x00
    Node_140087070* pNext;                  // 0x08
    char aKey[0x8];                         // 0x10
    Function_140087070 tCallback;           // 0x18
};

struct List_140087070
{
    Node_140087070* pPrev;                  // 0x00
    Node_140087070* pNext;                  // 0x08
    unsigned long long nSize;               // 0x10
};

// Empties the list: unlinks every node at once, then destroys each node's callback and frees the node.
// 0x0000000140087070
void sub_0000000140087070(List_140087070* pList)
{
    Node_140087070* pHead = (Node_140087070*)pList;
    Node_140087070* pNode = pList->pNext;
    pList->pNext = pHead;
    pList->pPrev = pHead;
    pList->nSize = 0;
    while (pNode != pHead)
    {
        Node_140087070* pNext = pNode->pNext;
        pNode->tCallback.~Function_140087070();
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pNext;
    }
}
