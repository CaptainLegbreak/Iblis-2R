// Source by chat 2r-7a4c (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// Clears the tree: erases every node (each right subtree recursively, then the node, walking left), then resets the
// header to empty.
struct Object_0000000140C18100
{
    void* p00;
    Object_0000000140C18100* pRight;                     // 0x08
    Object_0000000140C18100* pLeft;                      // 0x10
};
struct Tree_140C69BC0
{
    Object_0000000140C18100* pRoot;
    void* pFirst;                               // 0x08
    void* pLast;                                // 0x10
    void* pUnk18;
    long long nSize;                            // 0x20
};

void sub_0000000140C180B0(void* pTree, Object_0000000140C18100* pNode);   // 0x0000000140C180B0
void sub_0000000140C18100(void* pAllocator, Object_0000000140C18100* pNode);   // 0x0000000140C18100

// 0x0000000140C69BC0
void sub_0000000140C69BC0(Tree_140C69BC0* pTree)
{
    for (Object_0000000140C18100* pNode = pTree->pRoot; pNode;)
    {
        sub_0000000140C180B0(pTree, pNode->pRight);
        Object_0000000140C18100* pNext = pNode->pLeft;
        sub_0000000140C18100(nullptr, pNode);
        pNode = pNext;
    }
    pTree->pFirst = pTree;
    pTree->pRoot = nullptr;
    pTree->nSize = 0;
    pTree->pLast = pTree;
}
