struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Node_1407C35C0
{
    void* p0;                       // 0x00
    Node_1407C35C0* pRight;         // 0x08
    Node_1407C35C0* pLeft;          // 0x10
    char _unk0x18[8];
    char* pText;                    // 0x20
    unsigned long long nLength;     // 0x28
    long long nCapacity;            // 0x30
};

// 0x00000001407C35C0
void sub_00000001407C35C0(void* pTree, Node_1407C35C0* pNode)
{
    while (pNode)
    {
        sub_00000001407C35C0(pTree, pNode->pRight);
        Node_1407C35C0* pNext = pNode->pLeft;
        if (pNode->nCapacity >= 0)
        {
            char* pText = pNode->pText;
            sub_0000000140BB4BD0()->Free(pText);
        }
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pNext;
    }
}
