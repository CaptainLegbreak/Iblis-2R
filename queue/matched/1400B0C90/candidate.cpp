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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_1400881D0;
void sub_00000001400881D0(Object_1400881D0* pThis);   // 0x00000001400881D0

struct Node_1400B0C90
{
    void* p00;                      // 0x00
    Node_1400B0C90* pRight;         // 0x08
    Node_1400B0C90* pLeft;          // 0x10
    void* p18;                      // 0x18
    void* pText;                    // 0x20
    long long nLength;              // 0x28
    long long nCapacity;            // 0x30
    char aPad38[0x10];              // 0x38
    char aValue[0x08];              // 0x48
};

struct Tree_1400B0C90
{
    void Erase(Node_1400B0C90* pNode);
};

// 0x00000001400B0C90
void Tree_1400B0C90::Erase(Node_1400B0C90* pNode)
{
    while (pNode)
    {
        Erase(pNode->pRight);
        Node_1400B0C90* pNext = pNode->pLeft;
        sub_00000001400881D0((Object_1400881D0*)pNode->aValue);
        if (pNode->nCapacity >= 0)
        {
            void* pText = pNode->pText;
            sub_0000000140BB4BD0()->Free(pText);
        }
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pNext;
    }
}
