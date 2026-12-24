struct RBNode_1407AFBB0
{
    RBNode_1407AFBB0* pParent;      // 0x00
    RBNode_1407AFBB0* pLeft;        // 0x08
    RBNode_1407AFBB0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};

struct MapNode_140CA4220 : RBNode_1407AFBB0
{
    unsigned char nKey;             // 0x20
};

// The tree's header doubles as its end node: its parent is the root, its left and right the first and last nodes.
struct RBTree_140CA45F0
{
    RBNode_1407AFBB0* pRoot;                // 0x00
    RBNode_1407AFBB0* pLeftmost;            // 0x08
    RBNode_1407AFBB0* pRightmost;           // 0x10
    void* unk18;                            // 0x18
    unsigned long long nCount;              // 0x20
};
RBNode_1407AFBB0* sub_0000000140CA45F0(RBTree_140CA45F0* pTree, RBNode_1407AFBB0* pZ);   // 0x0000000140CA45F0

struct Tree_140C72420;
struct TreeNode_140C72420;
void sub_0000000140C72420(Tree_140C72420* pTree, TreeNode_140C72420* pNode);   // 0x0000000140C72420

inline RBNode_1407AFBB0* Next_140CA4220(RBNode_1407AFBB0* pNode)
{
    if (pNode->pRight)
    {
        pNode = pNode->pRight;
        while (pNode->pLeft)
            pNode = pNode->pLeft;
    }
    else
    {
        RBNode_1407AFBB0* pParent = pNode->pParent;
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
// 0x0000000140CA4220
unsigned long long sub_0000000140CA4220(RBTree_140CA45F0* pTree, const unsigned char& nKey)
{
    RBNode_1407AFBB0* pEnd = (RBNode_1407AFBB0*)pTree;
    RBNode_1407AFBB0* pFirst;
    RBNode_1407AFBB0* pNode = pTree->pRoot;
    RBNode_1407AFBB0* pLast = pEnd;
    for (;;)
    {
        if (!pNode)
        {
            pFirst = pLast;
            break;
        }
        if (((MapNode_140CA4220*)pNode)->nKey < nKey)
            pNode = pNode->pRight;
        else if (nKey < ((MapNode_140CA4220*)pNode)->nKey)
        {
            pLast = pNode;
            pNode = pNode->pLeft;
        }
        else
        {
            pFirst = pNode;
            pLast = Next_140CA4220(pNode);
            break;
        }
    }

    unsigned long long nOldCount = pTree->nCount;
    if (pFirst == pTree->pLeftmost && pLast == pEnd)
    {
        sub_0000000140C72420((Tree_140C72420*)pTree, (TreeNode_140C72420*)pTree->pRoot);
        pTree->pLeftmost = pEnd;
        pTree->pRoot = nullptr;
        pTree->nCount = 0;
        pTree->pRightmost = pEnd;
    }
    else
    {
        while (pFirst != pLast)
        {
            RBNode_1407AFBB0* pNext = Next_140CA4220(pFirst);
            sub_0000000140CA45F0(pTree, pFirst);
            pFirst = pNext;
        }
    }
    return nOldCount - pTree->nCount;
}
