struct sub_0000000141537B70_Node
{
    void* pLeft;
    sub_0000000141537B70_Node* pParent;
};

struct sub_0000000141537B70_Scary
{
    sub_0000000141537B70_Node* pHead;
};

struct sub_0000000141537B70_Tree
{
    void* pAllocator;
    sub_0000000141537B70_Scary* pScary;
};

void sub_0000000141537AD0(sub_0000000141537B70_Scary* pScary, void* pAllocator, sub_0000000141537B70_Node* pRoot);   // 0x0000000141537AD0
void sub_00000001407C3A90(void* pMemory, unsigned long long nSize);   // 0x00000001407C3A90

// 0x0000000141537B70
void sub_0000000141537B70(sub_0000000141537B70_Tree* pTree)
{
    sub_0000000141537B70_Scary* pScary = pTree->pScary;
    if (pScary != nullptr)
    {
        sub_0000000141537AD0(pScary, pTree->pAllocator, pScary->pHead->pParent);
        sub_00000001407C3A90(pScary->pHead, 0x48);
    }
}
