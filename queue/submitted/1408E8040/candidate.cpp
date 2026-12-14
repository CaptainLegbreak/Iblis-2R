// Frees every node of the subtree: each node's right subtree first, then its value and the node itself.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Shared_140144890;
void sub_0000000140144890(Shared_140144890** ppElement);   // 0x0000000140144890

struct Node_1408E8040
{
    void* unk0x00;
    Node_1408E8040* pRight;                 // 0x08
    Node_1408E8040* pNext;                  // 0x10
    void* unk0x18;
    void* pData;                            // 0x20
    unsigned long long nCount;              // 0x28
    long long nHandle;                      // 0x30, negative when the storage is not owned
    char unk0x38[0xE0 - 0x38];
    Shared_140144890* pShared;              // 0xE0
};

// 0x00000001408E8040
void sub_00000001408E8040(void* pTree, Node_1408E8040* pNode)
{
    while (pNode)
    {
        sub_00000001408E8040(pTree, pNode->pRight);
        Node_1408E8040* pNext = pNode->pNext;
        sub_0000000140144890(&pNode->pShared);
        if (pNode->nHandle >= 0)
        {
            void* pData = pNode->pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pNext;
    }
}
