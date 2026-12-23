struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Node_0000000140931D70
{
    char aUnk00[0x08];
    void* pKey;                             // 0x08
    Node_0000000140931D70* pNext;           // 0x10
    char aUnk18[0x28 - 0x18];
    char tValue[0x8];                       // 0x28
};

struct List_0000000140931D70
{
    Node_0000000140931D70* pHead;           // 0x00
};

struct sub_0000000140932B30_Node;
void sub_0000000140932B30(void* pTree, sub_0000000140932B30_Node* pNode);   // 0x0000000140932B30
struct Object_1409B4C60
{
    ~Object_1409B4C60();   // 0x00000001409B4C60
};

// Frees every node of the list: unlinks its key, destroys its value and returns the node to the allocator.
// 0x0000000140931D70
void sub_0000000140931D70(List_0000000140931D70* pList)
{
    Node_0000000140931D70* pNode = pList->pHead;
    while (pNode)
    {
        sub_0000000140932B30((void*)pList, (sub_0000000140932B30_Node*)pNode->pKey);
        Node_0000000140931D70* pNext = pNode->pNext;
        ((Object_1409B4C60*)(pNode->tValue))->~Object_1409B4C60();
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pNext;
    }
}
