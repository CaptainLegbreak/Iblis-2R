struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_0000000140932B30_Node
{
    void* pUnk00;
    sub_0000000140932B30_Node* pRight;      // 0x08
    sub_0000000140932B30_Node* pLeft;       // 0x10
    char pad18[0x10];
    char tValue[8];                         // 0x28
};

struct Object_1409B4C60
{
    ~Object_1409B4C60();   // 0x00000001409B4C60
};

// Frees a subtree: the right branch recursively, the left one in the loop; each node's value is destroyed first.
// 0x0000000140932B30
void sub_0000000140932B30(void* pTree, sub_0000000140932B30_Node* pNode)
{
    while (pNode)
    {
        sub_0000000140932B30(pTree, pNode->pRight);
        sub_0000000140932B30_Node* pNext = pNode->pLeft;
        ((Object_1409B4C60*)(pNode->tValue))->~Object_1409B4C60();
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pNext;
    }
}
