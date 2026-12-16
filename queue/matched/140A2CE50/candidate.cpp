struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Node_140A2CE50
{
    void* p00;                      // 0x00
    Node_140A2CE50* pRight;         // 0x08
    Node_140A2CE50* pLeft;          // 0x10
    char aKey[0x18];                // 0x18
    void* pText;                    // 0x30
    long long nLength;              // 0x38
    long long nCapacity;            // 0x40
};

struct Tree_140A2CE50
{
    void Erase(Node_140A2CE50* pNode);
};

// 0x0000000140A2CE50
void Tree_140A2CE50::Erase(Node_140A2CE50* pNode)
{
    while (pNode)
    {
        Erase(pNode->pRight);
        Node_140A2CE50* pNext = pNode->pLeft;
        if (pNode->nCapacity >= 0)
        {
            void* pText = pNode->pText;
            sub_0000000140BB4BD0()->Free(pText);
            pNode->pText = nullptr;
        }
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pNext;
    }
}
