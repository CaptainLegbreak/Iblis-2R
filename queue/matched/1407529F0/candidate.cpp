struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Node_1407529F0
{
    void* p0;                       // 0x00
    Node_1407529F0* pRight;         // 0x08
    Node_1407529F0* pLeft;          // 0x10
    char _unk0x18[8];
    char* pText;                    // 0x20
    unsigned long long nLength;     // 0x28
    long long nCapacity;            // 0x30
};

// 0x00000001407529F0
void sub_00000001407529F0(void* pTree, Node_1407529F0* pNode)
{
    while (pNode)
    {
        sub_00000001407529F0(pTree, pNode->pRight);
        Node_1407529F0* pNext = pNode->pLeft;
        if (pNode->nCapacity >= 0)
        {
            char* pText = pNode->pText;
            sub_0000000140B3AC60()->Free(pText);
        }
        sub_0000000140B3AC60()->Free(pNode);
        pNode = pNext;
    }
}
