// iblis: eh:sc
// Deletes a map's nodes: the right branch through a call, the left one in the loop.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Reset(void* pMemory);
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator** sub_0000000141536450();   // 0x0000000141536450
// iblis: differs this unit reads the instance as the allocator pointer it starts with
void sub_00000001415369E0(void* pMember) noexcept;   // 0x00000001415369E0
void sub_00000001407C3A90(void* pMemory, unsigned long long nSize);   // 0x00000001407C3A90
struct Memory_141537AD0
{
    void* pMemory;                          // 0x00
    int nKind;                              // 0x08

    ~Memory_141537AD0()
    {
        if (pMemory && nKind == 1)
            (*sub_0000000141536450())->Reset(pMemory);
    }
};
struct Member_141537AD0
{
    void* p;

    ~Member_141537AD0() { sub_00000001415369E0(this); }
};
struct Value_141537AD0
{
    Memory_141537AD0 tMemory;             // 0x00
    Member_141537AD0 tMember;             // 0x10
};
struct Node_141537AD0
{
    Node_141537AD0* pLeft;                // 0x00
    void* pParent;                          // 0x08
    Node_141537AD0* pRight;               // 0x10
    char nColor;                            // 0x18
    bool bNil;                              // 0x19
    Value_141537AD0 tValue;               // 0x20
    char unk0x38[0x10];
};

// 0x0000000141537AD0
void sub_0000000141537AD0(void* pTree, void* pAllocator, Node_141537AD0* pNode) noexcept
{
    while (!pNode->bNil)
    {
        sub_0000000141537AD0(pTree, pAllocator, pNode->pRight);
        Node_141537AD0* pOld = pNode;
        pNode = pNode->pLeft;
        pOld->tValue.~Value_141537AD0();
        sub_00000001407C3A90(pOld, sizeof(Node_141537AD0));
    }
}
