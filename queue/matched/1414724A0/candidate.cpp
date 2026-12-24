// Frees a tree branch: for each node down the left chain, frees its right subtree first (recursively), destroys the
// value at 0x28 and returns the node to the allocator.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Node_00000001414724A0
{
    void* pUnknown00;
    Node_00000001414724A0* pRight;          // 0x08
    Node_00000001414724A0* pLeft;           // 0x10
    unsigned char aUnknown18[0x08];
    unsigned char aValue[0x08];             // 0x20
};

struct Outer_141472710
{
    ~Outer_141472710();   // 0x0000000141472710
};

// 0x00000001414724A0
void sub_00000001414724A0(void* pTree, Node_00000001414724A0* pNode)
{
    while (pNode)
    {
        sub_00000001414724A0(pTree, pNode->pRight);
        Node_00000001414724A0* pNext = pNode->pLeft;
        ((Outer_141472710*)(pNode->aValue))->~Outer_141472710();
        sub_0000000140B3AC60()->Free(pNode);
        pNode = pNext;
    }
}
