// Clears the tree: erases every node (each right subtree recursively, then the node, walking left), then resets the
// header to empty.
struct sub_0000000140C180B0_Node
{
    void* p00;
    sub_0000000140C180B0_Node* pRight;                     // 0x08
    sub_0000000140C180B0_Node* pLeft;                      // 0x10
};
struct Tree_140C69BC0
{
    sub_0000000140C180B0_Node* pRoot;
    void* pFirst;                               // 0x08
    void* pLast;                                // 0x10
    void* pUnk18;
    long long nSize;                            // 0x20
};

void sub_0000000140C180B0(void* pTree, sub_0000000140C180B0_Node* pNode);   // 0x0000000140C180B0
void sub_0000000140C18100(void* pAllocator, sub_0000000140C180B0_Node* pNode);   // 0x0000000140C18100

// 0x0000000140C69BC0
void sub_0000000140C69BC0(Tree_140C69BC0* pTree)
{
    for (sub_0000000140C180B0_Node* pNode = pTree->pRoot; pNode;)
    {
        sub_0000000140C180B0(pTree, pNode->pRight);
        sub_0000000140C180B0_Node* pNext = pNode->pLeft;
        sub_0000000140C18100(nullptr, pNode);
        pNode = pNext;
    }
    pTree->pFirst = pTree;
    pTree->pRoot = nullptr;
    pTree->nSize = 0;
    pTree->pLast = pTree;
}
