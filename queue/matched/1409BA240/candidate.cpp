struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Node_1409BA240
{
    void* p00;                      // 0x00
    Node_1409BA240* pRight;         // 0x08
    Node_1409BA240* pLeft;          // 0x10
    char aKey[0x18];                // 0x18
    void* pText;                    // 0x30
    long long nLength;              // 0x38
    long long nCapacity;            // 0x40
};

struct Tree_1409BA240
{
    void Erase(Node_1409BA240* pNode);
};

// 0x00000001409BA240
void Tree_1409BA240::Erase(Node_1409BA240* pNode)
{
    while (pNode)
    {
        Erase(pNode->pRight);
        Node_1409BA240* pNext = pNode->pLeft;
        if (pNode->nCapacity >= 0)
        {
            void* pText = pNode->pText;
            sub_0000000140B3AC60()->Free(pText);
            pNode->pText = nullptr;
        }
        sub_0000000140B3AC60()->Free(pNode);
        pNode = pNext;
    }
}
