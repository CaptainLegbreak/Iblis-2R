// 0x000000014086B950  red-black tree rebalance after an insert (global root)
struct TreeNode_14086B950
{
    TreeNode_14086B950* pParent;            // 0x00
    TreeNode_14086B950* pLeft;              // 0x08
    TreeNode_14086B950* pRight;             // 0x10
    bool bBlack;                            // 0x18
};

extern TreeNode_14086B950* g_0000000141FA1028;   // 0x0000000141FA1028

inline void RotateLeft_14086B950(TreeNode_14086B950* pNode)
{
    TreeNode_14086B950* pChild = pNode->pRight;
    pNode->pRight = pChild->pLeft;
    if (pChild->pLeft)
        pChild->pLeft->pParent = pNode;
    pChild->pParent = pNode->pParent;
    if (pNode == g_0000000141FA1028)
        g_0000000141FA1028 = pChild;
    else if (pNode == pNode->pParent->pLeft)
        pNode->pParent->pLeft = pChild;
    else
        pNode->pParent->pRight = pChild;
    pChild->pLeft = pNode;
    pNode->pParent = pChild;
}

inline void RotateRight_14086B950(TreeNode_14086B950* pNode)
{
    TreeNode_14086B950* pChild = pNode->pLeft;
    pNode->pLeft = pChild->pRight;
    if (pChild->pRight)
        pChild->pRight->pParent = pNode;
    pChild->pParent = pNode->pParent;
    if (pNode == g_0000000141FA1028)
        g_0000000141FA1028 = pChild;
    else if (pNode == pNode->pParent->pRight)
        pNode->pParent->pRight = pChild;
    else
        pNode->pParent->pLeft = pChild;
    pChild->pRight = pNode;
    pNode->pParent = pChild;
}

// Restores the red-black rules after pNode was linked into the tree as a red leaf.
// 0x000000014086B950
void sub_000000014086B950(void* pTree, TreeNode_14086B950* pNode)
{
    while (pNode != g_0000000141FA1028 && !pNode->pParent->bBlack)
    {
        TreeNode_14086B950* pParent = pNode->pParent;
        TreeNode_14086B950* pGrand = pParent->pParent;
        if (pParent == pGrand->pLeft)
        {
            TreeNode_14086B950* pUncle = pGrand->pRight;
            if (pUncle && !pUncle->bBlack)
            {
                pNode->pParent->bBlack = true;
                pUncle->bBlack = true;
                pGrand->bBlack = false;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pRight)
                {
                    pNode = pNode->pParent;
                    RotateLeft_14086B950(pNode);
                }
                pNode->pParent->bBlack = true;
                pGrand->bBlack = false;
                RotateRight_14086B950(pGrand);
            }
        }
        else
        {
            TreeNode_14086B950* pUncle = pGrand->pLeft;
            if (pUncle && !pUncle->bBlack)
            {
                pNode->pParent->bBlack = true;
                pUncle->bBlack = true;
                pGrand->bBlack = false;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pLeft)
                {
                    pNode = pNode->pParent;
                    RotateRight_14086B950(pNode);
                }
                pNode->pParent->bBlack = true;
                pGrand->bBlack = false;
                RotateLeft_14086B950(pGrand);
            }
        }
    }
    g_0000000141FA1028->bBlack = true;
}
