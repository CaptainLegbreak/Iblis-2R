struct RBNode_140820CD0
{
    RBNode_140820CD0* pParent;      // 0x00
    RBNode_140820CD0* pLeft;        // 0x08
    RBNode_140820CD0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};

struct MapNode_140D26E30 : RBNode_140820CD0
{
    unsigned char nKey;             // 0x20
};

// The tree's header doubles as its end node: its parent is the root, its left and right the first and last nodes.
struct RBTree_140D27200
{
    RBNode_140820CD0* pRoot;                // 0x00
    RBNode_140820CD0* pLeftmost;            // 0x08
    RBNode_140820CD0* pRightmost;           // 0x10
    void* unk18;                            // 0x18
    unsigned long long nCount;              // 0x20
};
RBNode_140820CD0* sub_0000000140D27200(RBTree_140D27200* pTree, RBNode_140820CD0* pZ);   // 0x0000000140D27200

struct Tree_140CF2D80;
struct TreeNode_140CF2D80;
void sub_0000000140CF2D80(Tree_140CF2D80* pTree, TreeNode_140CF2D80* pNode);   // 0x0000000140CF2D80

inline RBNode_140820CD0* Next_140D26E30(RBNode_140820CD0* pNode)
{
    if (pNode->pRight)
    {
        pNode = pNode->pRight;
        while (pNode->pLeft)
            pNode = pNode->pLeft;
    }
    else
    {
        RBNode_140820CD0* pParent = pNode->pParent;
        while (pNode == pParent->pRight)
        {
            pNode = pParent;
            pParent = pParent->pParent;
        }
        if (pNode->pRight != pParent)
            pNode = pParent;
    }
    return pNode;
}

// Erases every entry with the key (clearing the whole tree at once when that is all of it); returns how many went.
// 0x0000000140D26E30
unsigned long long sub_0000000140D26E30(RBTree_140D27200* pTree, const unsigned char& nKey)
{
    RBNode_140820CD0* pEnd = (RBNode_140820CD0*)pTree;
    RBNode_140820CD0* pFirst;
    RBNode_140820CD0* pNode = pTree->pRoot;
    RBNode_140820CD0* pLast = pEnd;
    for (;;)
    {
        if (!pNode)
        {
            pFirst = pLast;
            break;
        }
        if (((MapNode_140D26E30*)pNode)->nKey < nKey)
            pNode = pNode->pRight;
        else if (nKey < ((MapNode_140D26E30*)pNode)->nKey)
        {
            pLast = pNode;
            pNode = pNode->pLeft;
        }
        else
        {
            pFirst = pNode;
            pLast = Next_140D26E30(pNode);
            break;
        }
    }

    unsigned long long nOldCount = pTree->nCount;
    if (pFirst == pTree->pLeftmost && pLast == pEnd)
    {
        sub_0000000140CF2D80((Tree_140CF2D80*)pTree, (TreeNode_140CF2D80*)pTree->pRoot);
        pTree->pLeftmost = pEnd;
        pTree->pRoot = nullptr;
        pTree->nCount = 0;
        pTree->pRightmost = pEnd;
    }
    else
    {
        while (pFirst != pLast)
        {
            RBNode_140820CD0* pNext = Next_140D26E30(pFirst);
            sub_0000000140D27200(pTree, pFirst);
            pFirst = pNext;
        }
    }
    return nOldCount - pTree->nCount;
}
