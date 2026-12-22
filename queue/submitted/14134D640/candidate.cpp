struct RBNode_140820CD0
{
    RBNode_140820CD0* pParent;      // 0x00
    RBNode_140820CD0* pLeft;        // 0x08
    RBNode_140820CD0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};

struct MapNode_14134D640 : RBNode_140820CD0
{
    unsigned long long nKey;        // 0x20
};

// The tree's header doubles as its end node: its parent is the root, its left and right the first and last nodes.
struct RBTree_14134D970
{
    RBNode_140820CD0* pRoot;                // 0x00
    RBNode_140820CD0* pLeftmost;            // 0x08
    RBNode_140820CD0* pRightmost;           // 0x10
    void* unk18;                            // 0x18
    unsigned long long nCount;              // 0x20
};
RBNode_140820CD0* sub_000000014134D970(RBTree_14134D970* pTree, RBNode_140820CD0* pZ);   // 0x000000014134D970

struct Node_14134D7B0;
void sub_000000014134D7B0(void* pTree, Node_14134D7B0* pNode);   // 0x000000014134D7B0

inline RBNode_140820CD0* Next_14134D640(RBNode_140820CD0* pNode)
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
// 0x000000014134D640
unsigned long long sub_000000014134D640(RBTree_14134D970* pTree, const unsigned long long& nKey)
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
        if (((MapNode_14134D640*)pNode)->nKey < nKey)
            pNode = pNode->pRight;
        else if (nKey < ((MapNode_14134D640*)pNode)->nKey)
        {
            pLast = pNode;
            pNode = pNode->pLeft;
        }
        else
        {
            pFirst = pNode;
            pLast = Next_14134D640(pNode);
            break;
        }
    }

    unsigned long long nOldCount = pTree->nCount;
    if (pFirst == pTree->pLeftmost && pLast == pEnd)
    {
        sub_000000014134D7B0(pTree, (Node_14134D7B0*)pTree->pRoot);
        pTree->pLeftmost = pEnd;
        pTree->pRoot = nullptr;
        pTree->nCount = 0;
        pTree->pRightmost = pEnd;
    }
    else
    {
        while (pFirst != pLast)
        {
            RBNode_140820CD0* pNext = Next_14134D640(pFirst);
            sub_000000014134D970(pTree, pFirst);
            pFirst = pNext;
        }
    }
    return nOldCount - pTree->nCount;
}
