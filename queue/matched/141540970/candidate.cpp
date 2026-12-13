// Red-black tree right rotation about a node (std::_Tree_val::_Rrotate).
struct TreeNode141540970
{
    TreeNode141540970* pLeft;     // 0x00
    TreeNode141540970* pParent;   // 0x08
    TreeNode141540970* pRight;    // 0x10
    char nColor;                  // 0x18
    char bIsNil;                  // 0x19
};

struct Tree141540970
{
    TreeNode141540970* pHead;     // 0x00

    void Rrotate(TreeNode141540970* pWhere);
};

// 0x0000000141540970
void Tree141540970::Rrotate(TreeNode141540970* pWhere)
{
    TreeNode141540970* pNode = pWhere->pLeft;
    pWhere->pLeft = pNode->pRight;
    if (!pNode->pRight->bIsNil)
        pNode->pRight->pParent = pWhere;
    pNode->pParent = pWhere->pParent;
    if (pWhere == pHead->pParent)
        pHead->pParent = pNode;
    else if (pWhere == pWhere->pParent->pRight)
        pWhere->pParent->pRight = pNode;
    else
        pWhere->pParent->pLeft = pNode;
    pNode->pRight = pWhere;
    pWhere->pParent = pNode;
}
