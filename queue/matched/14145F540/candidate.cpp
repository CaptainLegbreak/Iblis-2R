struct TreeNode_14145F540
{
    TreeNode_14145F540* pParent;            // 0x00
    TreeNode_14145F540* pLeft;              // 0x08
    TreeNode_14145F540* pRight;             // 0x10
};

struct Tree_140510DA0;
void sub_0000000140510DA0(Tree_140510DA0* pTree);   // 0x0000000140510DA0
TreeNode_14145F540* sub_0000000140562AF0(Tree_140510DA0* pTree, TreeNode_14145F540* pSource, Tree_140510DA0* pParent);   // 0x0000000140562AF0

// A tree whose header doubles as the end node: root, leftmost and rightmost, a colour byte and the count.
struct Tree_140510DA0
{
    TreeNode_14145F540* pRoot;              // 0x00
    void* pFirst;                        // 0x08
    void* pLast;                       // 0x10
    unsigned char nColor;                   // 0x18
    unsigned long long nSize;              // 0x20

    static TreeNode_14145F540* Minimum(TreeNode_14145F540* pNode)
    {
        while (pNode->pLeft)
            pNode = pNode->pLeft;
        return pNode;
    }
    static TreeNode_14145F540* Maximum(TreeNode_14145F540* pNode)
    {
        while (pNode->pRight)
            pNode = pNode->pRight;
        return pNode;
    }
};

// Copy constructor: starts empty, then clones the other tree's nodes and takes its count.
// 0x000000014145F540
Tree_140510DA0* sub_000000014145F540(Tree_140510DA0* pThis, const Tree_140510DA0* pOther)
{
    pThis->pFirst = pThis;
    pThis->pRoot = nullptr;
    pThis->pLast = pThis;
    pThis->nColor = 0;
    pThis->nSize = 0;
    if (pThis != pOther)
    {
        sub_0000000140510DA0(pThis);
        if (pOther->pRoot)
        {
            pThis->pRoot = sub_0000000140562AF0(pThis, pOther->pRoot, pThis);
            pThis->pFirst = Tree_140510DA0::Minimum(pThis->pRoot);
            pThis->pLast = Tree_140510DA0::Maximum(pThis->pRoot);
            pThis->nSize = pOther->nSize;
        }
    }
    return pThis;
}
