// Restores the red-black properties of a tree after a black node was removed: pNode (possibly null) took its
// place under pParent; recolours or rotates around pParent and the sibling until the extra black is absorbed.
struct RBNode_1407AFBB0
{
    RBNode_1407AFBB0* pParent;      // 0x00
    RBNode_1407AFBB0* pLeft;        // 0x08
    RBNode_1407AFBB0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};

static inline void RotateLeft_1407AFBB0(RBNode_1407AFBB0** ppRoot, RBNode_1407AFBB0* pNode)
{
    RBNode_1407AFBB0* pChild = pNode->pRight;
    pNode->pRight = pChild->pLeft;
    if (pChild->pLeft)
        pChild->pLeft->pParent = pNode;
    pChild->pParent = pNode->pParent;
    if (pNode == *ppRoot)
        *ppRoot = pChild;
    else if (pNode == pNode->pParent->pLeft)
        pNode->pParent->pLeft = pChild;
    else
        pNode->pParent->pRight = pChild;
    pChild->pLeft = pNode;
    pNode->pParent = pChild;
}

static inline void RotateRight_1407AFBB0(RBNode_1407AFBB0** ppRoot, RBNode_1407AFBB0* pNode)
{
    RBNode_1407AFBB0* pChild = pNode->pLeft;
    pNode->pLeft = pChild->pRight;
    if (pChild->pRight)
        pChild->pRight->pParent = pNode;
    pChild->pParent = pNode->pParent;
    if (pNode == *ppRoot)
        *ppRoot = pChild;
    else if (pNode == pNode->pParent->pRight)
        pNode->pParent->pRight = pChild;
    else
        pNode->pParent->pLeft = pChild;
    pChild->pRight = pNode;
    pNode->pParent = pChild;
}

// 0x00000001407AFBB0
void sub_00000001407AFBB0(RBNode_1407AFBB0** ppRoot, RBNode_1407AFBB0* pNode, RBNode_1407AFBB0* pParent)
{
    while (pNode != *ppRoot && (!pNode || pNode->nColor == 1))
    {
        if (pNode == pParent->pLeft)
        {
            RBNode_1407AFBB0* pSibling = pParent->pRight;
            if (pSibling->nColor == 0)
            {
                pSibling->nColor = 1;
                pParent->nColor = 0;
                RotateLeft_1407AFBB0(ppRoot, pParent);
                pSibling = pParent->pRight;
            }
            if ((!pSibling->pLeft || pSibling->pLeft->nColor == 1) && (!pSibling->pRight || pSibling->pRight->nColor == 1))
            {
                pSibling->nColor = 0;
                pNode = pParent;
                pParent = pParent->pParent;
            }
            else
            {
                if (!pSibling->pRight || pSibling->pRight->nColor == 1)
                {
                    pSibling->pLeft->nColor = 1;
                    pSibling->nColor = 0;
                    RotateRight_1407AFBB0(ppRoot, pSibling);
                    pSibling = pParent->pRight;
                }
                pSibling->nColor = pParent->nColor;
                pParent->nColor = 1;
                if (pSibling->pRight)
                    pSibling->pRight->nColor = 1;
                RotateLeft_1407AFBB0(ppRoot, pParent);
                break;
            }
        }
        else
        {
            RBNode_1407AFBB0* pSibling = pParent->pLeft;
            if (pSibling->nColor == 0)
            {
                pSibling->nColor = 1;
                pParent->nColor = 0;
                RotateRight_1407AFBB0(ppRoot, pParent);
                pSibling = pParent->pLeft;
            }
            if ((!pSibling->pRight || pSibling->pRight->nColor == 1) && (!pSibling->pLeft || pSibling->pLeft->nColor == 1))
            {
                pSibling->nColor = 0;
                pNode = pParent;
                pParent = pParent->pParent;
            }
            else
            {
                if (!pSibling->pLeft || pSibling->pLeft->nColor == 1)
                {
                    pSibling->pRight->nColor = 1;
                    pSibling->nColor = 0;
                    RotateLeft_1407AFBB0(ppRoot, pSibling);
                    pSibling = pParent->pLeft;
                }
                pSibling->nColor = pParent->nColor;
                pParent->nColor = 1;
                if (pSibling->pLeft)
                    pSibling->pLeft->nColor = 1;
                RotateRight_1407AFBB0(ppRoot, pParent);
                break;
            }
        }
    }
    if (pNode)
        pNode->nColor = 1;
}
