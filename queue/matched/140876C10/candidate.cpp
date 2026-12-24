// Frees every node of the subtree: each node's right subtree first, then its value and the node itself.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Shared_14011F490;
void sub_000000014011F490(Shared_14011F490** ppElement);   // 0x000000014011F490

struct Node_140876C10
{
    void* unk0x00;
    Node_140876C10* pRight;                 // 0x08
    Node_140876C10* pNext;                  // 0x10
    void* unk0x18;
    void* pData;                            // 0x20
    unsigned long long nCount;              // 0x28
    long long nHandle;                      // 0x30, negative when the storage is not owned
    char unk0x38[0xE0 - 0x38];
    Shared_14011F490* pShared;              // 0xE0
};

// 0x0000000140876C10
void sub_0000000140876C10(void* pTree, Node_140876C10* pNode)
{
    while (pNode)
    {
        sub_0000000140876C10(pTree, pNode->pRight);
        Node_140876C10* pNext = pNode->pNext;
        sub_000000014011F490(&pNode->pShared);
        if (pNode->nHandle >= 0)
        {
            void* pData = pNode->pData;
            sub_0000000140B3AC60()->Free(pData);
        }
        sub_0000000140B3AC60()->Free(pNode);
        pNode = pNext;
    }
}
