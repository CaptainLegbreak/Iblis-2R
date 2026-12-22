// 0x0000000140D49B80  red-black tree rebalance after an insert (global root)
struct TreeNode_140D49B80
{
    TreeNode_140D49B80* pParent;            // 0x00
    TreeNode_140D49B80* pLeft;              // 0x08
    TreeNode_140D49B80* pRight;             // 0x10
    bool bBlack;                            // 0x18
};

extern TreeNode_140D49B80* g_0000000141D23BF8;   // 0x0000000141D23BF8
// iblis: differs the other unit only takes its address as raw bytes; here it is the root pointer of the tree

inline void RotateLeft_140D49B80(TreeNode_140D49B80* pNode)
{
    TreeNode_140D49B80* pChild = pNode->pRight;
    pNode->pRight = pChild->pLeft;
    if (pChild->pLeft)
        pChild->pLeft->pParent = pNode;
    pChild->pParent = pNode->pParent;
    if (pNode == g_0000000141D23BF8)
        g_0000000141D23BF8 = pChild;
    else if (pNode == pNode->pParent->pLeft)
        pNode->pParent->pLeft = pChild;
    else
        pNode->pParent->pRight = pChild;
    pChild->pLeft = pNode;
    pNode->pParent = pChild;
}

inline void RotateRight_140D49B80(TreeNode_140D49B80* pNode)
{
    TreeNode_140D49B80* pChild = pNode->pLeft;
    pNode->pLeft = pChild->pRight;
    if (pChild->pRight)
        pChild->pRight->pParent = pNode;
    pChild->pParent = pNode->pParent;
    if (pNode == g_0000000141D23BF8)
        g_0000000141D23BF8 = pChild;
    else if (pNode == pNode->pParent->pRight)
        pNode->pParent->pRight = pChild;
    else
        pNode->pParent->pLeft = pChild;
    pChild->pRight = pNode;
    pNode->pParent = pChild;
}

// Restores the red-black rules after pNode was linked into the tree as a red leaf.
// 0x0000000140D49B80
void sub_0000000140D49B80(void* pTree, TreeNode_140D49B80* pNode)
{
    while (pNode != g_0000000141D23BF8 && !pNode->pParent->bBlack)
    {
        TreeNode_140D49B80* pParent = pNode->pParent;
        TreeNode_140D49B80* pGrand = pParent->pParent;
        if (pParent == pGrand->pLeft)
        {
            TreeNode_140D49B80* pUncle = pGrand->pRight;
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
                    RotateLeft_140D49B80(pNode);
                }
                pNode->pParent->bBlack = true;
                pGrand->bBlack = false;
                RotateRight_140D49B80(pGrand);
            }
        }
        else
        {
            TreeNode_140D49B80* pUncle = pGrand->pLeft;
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
                    RotateRight_140D49B80(pNode);
                }
                pNode->pParent->bBlack = true;
                pGrand->bBlack = false;
                RotateLeft_140D49B80(pGrand);
            }
        }
    }
    g_0000000141D23BF8->bBlack = true;
}
