// Source by chat 2r-7a4c (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// Clears the tree: erases every node (each right subtree recursively, then the node, walking left), then resets the
// header to empty.
struct Object_0000000140B9D430
{
    void* p00;
    Object_0000000140B9D430* pRight;                     // 0x08
    Object_0000000140B9D430* pLeft;                      // 0x10
};
struct Tree_140BEE770
{
    Object_0000000140B9D430* pRoot;
    void* pFirst;                               // 0x08
    void* pLast;                                // 0x10
    void* pUnk18;
    long long nSize;                            // 0x20
};

void sub_0000000140B9D3E0(void* pTree, Object_0000000140B9D430* pNode);   // 0x0000000140B9D3E0
void sub_0000000140B9D430(void* pAllocator, Object_0000000140B9D430* pNode);   // 0x0000000140B9D430

// 0x0000000140BEE770
void sub_0000000140BEE770(Tree_140BEE770* pTree)
{
    for (Object_0000000140B9D430* pNode = pTree->pRoot; pNode;)
    {
        sub_0000000140B9D3E0(pTree, pNode->pRight);
        Object_0000000140B9D430* pNext = pNode->pLeft;
        sub_0000000140B9D430(nullptr, pNode);
        pNode = pNext;
    }
    pTree->pFirst = pTree;
    pTree->pRoot = nullptr;
    pTree->nSize = 0;
    pTree->pLast = pTree;
}
