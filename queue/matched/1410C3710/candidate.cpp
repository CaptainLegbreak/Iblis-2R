// Frees the whole tree from its root (the first field): for each node down the left chain, frees its right subtree
// through sub_00000001410C3950, destroys the value at 0x28 and returns the node to the allocator.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Node_00000001410C3950
{
    void* pUnknown00;
    Node_00000001410C3950* pRight;          // 0x08
    Node_00000001410C3950* pLeft;           // 0x10
    unsigned char aUnknown18[0x10];
    unsigned char aValue[0x08];             // 0x28
};

struct Object_1410C3580;
void sub_00000001410C3580(Object_1410C3580* pObject);   // 0x00000001410C3580

void sub_00000001410C3950(void* pTree, Node_00000001410C3950* pNode);   // 0x00000001410C3950

struct Tree_00000001410C3710
{
    Node_00000001410C3950* pRoot;
};

// 0x00000001410C3710
void sub_00000001410C3710(Tree_00000001410C3710* pTree)
{
    Node_00000001410C3950* pNode = pTree->pRoot;
    while (pNode)
    {
        sub_00000001410C3950(pTree, pNode->pRight);
        Node_00000001410C3950* pNext = pNode->pLeft;
        sub_00000001410C3580((Object_1410C3580*)pNode->aValue);
        sub_0000000140B3AC60()->Free(pNode);
        pNode = pNext;
    }
}
