struct Node_1414A9490
{
    void* pLeft;
    Node_1414A9490* pParent;
};

struct sub_00000001414A9530_Scary
{
    Node_1414A9490* pHead;
};

struct sub_00000001414A9530_Tree
{
    void* pAllocator;
    sub_00000001414A9530_Scary* pScary;
};

void sub_00000001414A9490(void* pTree, void* pAllocator, Node_1414A9490* pNode) noexcept;   // 0x00000001414A9490
void sub_0000000140752EC0(void* pMemory, unsigned long long nSize);   // 0x0000000140752EC0

// 0x00000001414A9530
void sub_00000001414A9530(sub_00000001414A9530_Tree* pTree)
{
    sub_00000001414A9530_Scary* pScary = pTree->pScary;
    if (pScary != nullptr)
    {
        sub_00000001414A9490((void*)pScary, pTree->pAllocator, pScary->pHead->pParent);
        sub_0000000140752EC0(pScary->pHead, 0x48);
    }
}
