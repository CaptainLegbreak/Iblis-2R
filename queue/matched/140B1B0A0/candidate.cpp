// iblis: eh:sc
// Deletes a tree's nodes: the right branch through a call, the left one in the loop.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Reset(void* pMemory);
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0() noexcept;   // 0x0000000140BB4BD0
struct Node_140B1B0A0
{
    void* pParent;                          // 0x00
    Node_140B1B0A0* pRight;               // 0x08
    Node_140B1B0A0* pLeft;                // 0x10
};
struct Tree;
void sub_00000001401047C0(Tree* pTree, Node_140B1B0A0* pNode);   // 0x00000001401047C0
// iblis: differs this unit's own view of the types; same registers and sizes
struct Owner_140B1B0A0
{
    Node_140B1B0A0* pRoot;                // 0x00
};

// 0x0000000140B1B0A0
void sub_0000000140B1B0A0(Owner_140B1B0A0* pOwner) noexcept
{
    Node_140B1B0A0* pNode = pOwner->pRoot;
    while (pNode)
    {
        sub_00000001401047C0((Tree*)pOwner, pNode->pRight);
        Node_140B1B0A0* pLeft = pNode->pLeft;
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pLeft;
    }
}
