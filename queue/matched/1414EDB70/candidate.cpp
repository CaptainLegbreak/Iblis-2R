struct TreeNode_1414EDB70
{
    TreeNode_1414EDB70* pParent;            // 0x00
    TreeNode_1414EDB70* pLeft;              // 0x08
    TreeNode_1414EDB70* pRight;             // 0x10
};

struct Tree_14057F7B0;
void sub_000000014057F7B0(Tree_14057F7B0* pTree);   // 0x000000014057F7B0
TreeNode_1414EDB70* sub_00000001405D16A0(Tree_14057F7B0* pTree, TreeNode_1414EDB70* pSource, Tree_14057F7B0* pParent);   // 0x00000001405D16A0

// A tree whose header doubles as the end node: root, leftmost and rightmost, a colour byte and the count.
struct Tree_14057F7B0
{
    TreeNode_1414EDB70* pRoot;              // 0x00
    void* pFirst;                        // 0x08
    void* pLast;                       // 0x10
    unsigned char nColor;                   // 0x18
    unsigned long long nSize;              // 0x20

    static TreeNode_1414EDB70* Minimum(TreeNode_1414EDB70* pNode)
    {
        while (pNode->pLeft)
            pNode = pNode->pLeft;
        return pNode;
    }
    static TreeNode_1414EDB70* Maximum(TreeNode_1414EDB70* pNode)
    {
        while (pNode->pRight)
            pNode = pNode->pRight;
        return pNode;
    }
};

// Copy constructor: starts empty, then clones the other tree's nodes and takes its count.
// 0x00000001414EDB70
Tree_14057F7B0* sub_00000001414EDB70(Tree_14057F7B0* pThis, const Tree_14057F7B0* pOther)
{
    pThis->pFirst = pThis;
    pThis->pRoot = nullptr;
    pThis->pLast = pThis;
    pThis->nColor = 0;
    pThis->nSize = 0;
    if (pThis != pOther)
    {
        sub_000000014057F7B0(pThis);
        if (pOther->pRoot)
        {
            pThis->pRoot = sub_00000001405D16A0(pThis, pOther->pRoot, pThis);
            pThis->pFirst = Tree_14057F7B0::Minimum(pThis->pRoot);
            pThis->pLast = Tree_14057F7B0::Maximum(pThis->pRoot);
            pThis->nSize = pOther->nSize;
        }
    }
    return pThis;
}
