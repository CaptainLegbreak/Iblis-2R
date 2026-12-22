// 0x00000001408DCE50  red-black tree rebalance after an insert (global root)
struct TreeNode_1408DCE50
{
    TreeNode_1408DCE50* pParent;            // 0x00
    TreeNode_1408DCE50* pLeft;              // 0x08
    TreeNode_1408DCE50* pRight;             // 0x10
    bool bBlack;                            // 0x18
};

extern TreeNode_1408DCE50* g_0000000142090638;   // 0x0000000142090638
// iblis: differs the other unit only takes its address as raw bytes; here it is the root pointer of the tree

inline void RotateLeft_1408DCE50(TreeNode_1408DCE50* pNode)
{
    TreeNode_1408DCE50* pChild = pNode->pRight;
    pNode->pRight = pChild->pLeft;
    if (pChild->pLeft)
        pChild->pLeft->pParent = pNode;
    pChild->pParent = pNode->pParent;
    if (pNode == g_0000000142090638)
        g_0000000142090638 = pChild;
    else if (pNode == pNode->pParent->pLeft)
        pNode->pParent->pLeft = pChild;
    else
        pNode->pParent->pRight = pChild;
    pChild->pLeft = pNode;
    pNode->pParent = pChild;
}

inline void RotateRight_1408DCE50(TreeNode_1408DCE50* pNode)
{
    TreeNode_1408DCE50* pChild = pNode->pLeft;
    pNode->pLeft = pChild->pRight;
    if (pChild->pRight)
        pChild->pRight->pParent = pNode;
    pChild->pParent = pNode->pParent;
    if (pNode == g_0000000142090638)
        g_0000000142090638 = pChild;
    else if (pNode == pNode->pParent->pRight)
        pNode->pParent->pRight = pChild;
    else
        pNode->pParent->pLeft = pChild;
    pChild->pRight = pNode;
    pNode->pParent = pChild;
}

// Restores the red-black rules after pNode was linked into the tree as a red leaf.
// 0x00000001408DCE50
void sub_00000001408DCE50(void* pTree, TreeNode_1408DCE50* pNode)
{
    while (pNode != g_0000000142090638 && !pNode->pParent->bBlack)
    {
        TreeNode_1408DCE50* pParent = pNode->pParent;
        TreeNode_1408DCE50* pGrand = pParent->pParent;
        if (pParent == pGrand->pLeft)
        {
            TreeNode_1408DCE50* pUncle = pGrand->pRight;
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
                    RotateLeft_1408DCE50(pNode);
                }
                pNode->pParent->bBlack = true;
                pGrand->bBlack = false;
                RotateRight_1408DCE50(pGrand);
            }
        }
        else
        {
            TreeNode_1408DCE50* pUncle = pGrand->pLeft;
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
                    RotateRight_1408DCE50(pNode);
                }
                pNode->pParent->bBlack = true;
                pGrand->bBlack = false;
                RotateLeft_1408DCE50(pGrand);
            }
        }
    }
    g_0000000142090638->bBlack = true;
}
