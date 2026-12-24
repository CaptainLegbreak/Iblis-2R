struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct TreeNode
{
    void* pParent;       // +0x00
    TreeNode* pRight;    // +0x08
    TreeNode* pLeft;     // +0x10
};

void sub_00000001400A5B20(void* pTree, TreeNode* pNode);   // 0x00000001400A5B20

struct Tree_1400A5680
{
    TreeNode* pRoot;                        // 0x00
    void* pFirst;                           // 0x08, points at the tree itself when empty
    void* pLast;                            // 0x10, points at the tree itself when empty
    char unk0x18[8];
    unsigned long long nCount;              // 0x20
};

// Clears the tree: frees every node, then resets it to the empty state.
// 0x00000001400A5680
void sub_00000001400A5680(Tree_1400A5680* pTree)
{
    TreeNode* pNode = pTree->pRoot;
    while (pNode)
    {
        sub_00000001400A5B20(pTree, pNode->pRight);
        TreeNode* pNext = pNode->pLeft;
        sub_0000000140B3AC60()->Free(pNode);
        pNode = pNext;
    }
    pTree->pFirst = pTree;
    pTree->pRoot = nullptr;
    pTree->nCount = 0;
    pTree->pLast = pTree;
}
