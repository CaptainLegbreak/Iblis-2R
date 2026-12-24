struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Node_00000001408C0500
{
    char aUnk00[0x08];
    void* pKey;                             // 0x08
    Node_00000001408C0500* pNext;           // 0x10
    char aUnk18[0x28 - 0x18];
    char tValue[0x8];                       // 0x28
};

struct List_00000001408C0500
{
    Node_00000001408C0500* pHead;           // 0x00
};

struct sub_00000001408C12C0_Node;
void sub_00000001408C12C0(void* pTree, sub_00000001408C12C0_Node* pNode);   // 0x00000001408C12C0
struct Object_140942010
{
    ~Object_140942010();   // 0x0000000140942010
};

// Frees every node of the list: unlinks its key, destroys its value and returns the node to the allocator.
// 0x00000001408C0500
void sub_00000001408C0500(List_00000001408C0500* pList)
{
    Node_00000001408C0500* pNode = pList->pHead;
    while (pNode)
    {
        sub_00000001408C12C0((void*)pList, (sub_00000001408C12C0_Node*)pNode->pKey);
        Node_00000001408C0500* pNext = pNode->pNext;
        ((Object_140942010*)(pNode->tValue))->~Object_140942010();
        sub_0000000140B3AC60()->Free(pNode);
        pNode = pNext;
    }
}
