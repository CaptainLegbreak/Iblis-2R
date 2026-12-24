// Frees a node: its two buffers, its index entry, then the node itself.
struct Allocator_00000001409B7400
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Node_00000001409B7400
{
    char unk0x00[0x08];
    char* pIndex;   // 0x08
    char unk0x10[0x08];
    void* pKey;   // 0x18
    char unk0x20[0x18];
    void* pSecond;   // 0x38
    char unk0x40[0x08];
    void* pFirst;   // 0x48
};

struct Owner_00000001409B7400
{
    char unk0x00[0x10];
    Allocator_00000001409B7400* pAllocator;   // 0x10
};

void sub_00000001409A4740(char* pIndex, void* pKey);   // 0x00000001409A4740
// iblis: differs the last two arguments are never read by the callee, and this caller leaves them unset

// 0x00000001409B7400
void sub_00000001409B7400(Owner_00000001409B7400* pThis, Node_00000001409B7400* pNode)
{
    if (!pNode)
    {
        return;
    }
    pThis->pAllocator->Free(pNode->pFirst);
    pThis->pAllocator->Free(pNode->pSecond);
    sub_00000001409A4740(pNode->pIndex, pNode->pKey);
    pThis->pAllocator->Free(pNode);
}
