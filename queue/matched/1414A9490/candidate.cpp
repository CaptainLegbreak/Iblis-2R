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
IAllocator** sub_00000001414A7E10();   // 0x00000001414A7E10
// iblis: differs this unit reads the instance as the allocator pointer it starts with
void sub_00000001414A83A0(void* pMember) noexcept;   // 0x00000001414A83A0
void sub_0000000140752EC0(void* pMemory, unsigned long long nSize);   // 0x0000000140752EC0
struct Memory_1414A9490
{
    void* pMemory;                          // 0x00
    int nKind;                              // 0x08

    ~Memory_1414A9490()
    {
        if (pMemory && nKind == 1)
            (*sub_00000001414A7E10())->Reset(pMemory);
    }
};
struct Member_1414A9490
{
    void* p;

    ~Member_1414A9490() { sub_00000001414A83A0(this); }
};
struct Value_1414A9490
{
    Memory_1414A9490 tMemory;             // 0x00
    Member_1414A9490 tMember;             // 0x10
};
struct Node_1414A9490
{
    Node_1414A9490* pLeft;                // 0x00
    void* pParent;                          // 0x08
    Node_1414A9490* pRight;               // 0x10
    char nColor;                            // 0x18
    bool bNil;                              // 0x19
    Value_1414A9490 tValue;               // 0x20
    char unk0x38[0x10];
};

// 0x00000001414A9490
void sub_00000001414A9490(void* pTree, void* pAllocator, Node_1414A9490* pNode) noexcept
{
    while (!pNode->bNil)
    {
        sub_00000001414A9490(pTree, pAllocator, pNode->pRight);
        Node_1414A9490* pOld = pNode;
        pNode = pNode->pLeft;
        pOld->tValue.~Value_1414A9490();
        sub_0000000140752EC0(pOld, sizeof(Node_1414A9490));
    }
}
