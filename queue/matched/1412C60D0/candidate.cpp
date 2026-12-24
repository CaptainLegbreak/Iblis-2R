struct RBNode_1407AFBB0
{
    RBNode_1407AFBB0* pParent;      // 0x00
    RBNode_1407AFBB0* pLeft;        // 0x08
    RBNode_1407AFBB0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};

struct MapNode_1412C60D0 : RBNode_1407AFBB0
{
    unsigned long long nKey;        // 0x20
};

// The tree's header doubles as its end node: its parent is the root, its left and right the first and last nodes.
struct RBTree_1412C6400
{
    RBNode_1407AFBB0* pRoot;                // 0x00
    RBNode_1407AFBB0* pLeftmost;            // 0x08
    RBNode_1407AFBB0* pRightmost;           // 0x10
    void* unk18;                            // 0x18
    unsigned long long nCount;              // 0x20
};
RBNode_1407AFBB0* sub_00000001412C6400(RBTree_1412C6400* pTree, RBNode_1407AFBB0* pZ);   // 0x00000001412C6400

struct Node_1412C6240;
void sub_00000001412C6240(void* pTree, Node_1412C6240* pNode);   // 0x00000001412C6240

inline RBNode_1407AFBB0* Next_1412C60D0(RBNode_1407AFBB0* pNode)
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
// 0x00000001412C60D0
unsigned long long sub_00000001412C60D0(RBTree_1412C6400* pTree, const unsigned long long& nKey)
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
        if (((MapNode_1412C60D0*)pNode)->nKey < nKey)
            pNode = pNode->pRight;
        else if (nKey < ((MapNode_1412C60D0*)pNode)->nKey)
        {
            pLast = pNode;
            pNode = pNode->pLeft;
        }
        else
        {
            pFirst = pNode;
            pLast = Next_1412C60D0(pNode);
            break;
        }
    }

    unsigned long long nOldCount = pTree->nCount;
    if (pFirst == pTree->pLeftmost && pLast == pEnd)
    {
        sub_00000001412C6240(pTree, (Node_1412C6240*)pTree->pRoot);
        pTree->pLeftmost = pEnd;
        pTree->pRoot = nullptr;
        pTree->nCount = 0;
        pTree->pRightmost = pEnd;
    }
    else
    {
        while (pFirst != pLast)
        {
            RBNode_1407AFBB0* pNext = Next_1412C60D0(pFirst);
            sub_00000001412C6400(pTree, pFirst);
            pFirst = pNext;
        }
    }
    return nOldCount - pTree->nCount;
}
