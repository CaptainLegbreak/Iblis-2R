// Frees a tree of nodes: walks down one side, recursing into the other; each node's value is destroyed, its owned
// string buffer is freed when the capacity is not negative, and the node goes back to the default allocator.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_140079380;
void sub_0000000140079380(Object_140079380* pThis);   // 0x0000000140079380

struct Node_14009FE80
{
    void* p00;                      // 0x00
    Node_14009FE80* pRight;         // 0x08
    Node_14009FE80* pLeft;          // 0x10
    void* p18;                      // 0x18
    void* pText;                    // 0x20
    long long nLength;              // 0x28
    long long nCapacity;            // 0x30
    char aPad38[0x10];              // 0x38
    char aValue[0x08];              // 0x48
};

struct Tree_14009FE80
{
    void Erase(Node_14009FE80* pNode);
};

// 0x000000014009FE80
void Tree_14009FE80::Erase(Node_14009FE80* pNode)
{
    while (pNode)
    {
        Erase(pNode->pRight);
        Node_14009FE80* pNext = pNode->pLeft;
        sub_0000000140079380((Object_140079380*)pNode->aValue);
        if (pNode->nCapacity >= 0)
        {
            void* pText = pNode->pText;
            sub_0000000140B3AC60()->Free(pText);
        }
        sub_0000000140B3AC60()->Free(pNode);
        pNode = pNext;
    }
}
