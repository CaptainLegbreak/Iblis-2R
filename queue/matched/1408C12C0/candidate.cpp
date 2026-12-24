struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct sub_00000001408C12C0_Node
{
    void* pUnk00;
    sub_00000001408C12C0_Node* pRight;      // 0x08
    sub_00000001408C12C0_Node* pLeft;       // 0x10
    char pad18[0x10];
    char tValue[8];                         // 0x28
};

struct Object_140942010
{
    ~Object_140942010();   // 0x0000000140942010
};

// Frees a subtree: the right branch recursively, the left one in the loop; each node's value is destroyed first.
// 0x00000001408C12C0
void sub_00000001408C12C0(void* pTree, sub_00000001408C12C0_Node* pNode)
{
    while (pNode)
    {
        sub_00000001408C12C0(pTree, pNode->pRight);
        sub_00000001408C12C0_Node* pNext = pNode->pLeft;
        ((Object_140942010*)(pNode->tValue))->~Object_140942010();
        sub_0000000140B3AC60()->Free(pNode);
        pNode = pNext;
    }
}
