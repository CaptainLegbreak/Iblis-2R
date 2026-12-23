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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Node_0000000141147F90
{
    void* pUnknown00;
    Node_0000000141147F90* pRight;          // 0x08
    Node_0000000141147F90* pLeft;           // 0x10
    unsigned char aUnknown18[0x10];
    unsigned char aValue[0x08];             // 0x28
};

struct Object_141147BC0;
void sub_0000000141147BC0(Object_141147BC0* pObject);   // 0x0000000141147BC0

// 0x0000000141147F90
void sub_0000000141147F90(void* pTree, Node_0000000141147F90* pNode)
{
    while (pNode)
    {
        sub_0000000141147F90(pTree, pNode->pRight);
        Node_0000000141147F90* pNext = pNode->pLeft;
        sub_0000000141147BC0((Object_141147BC0*)pNode->aValue);
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pNext;
    }
}
