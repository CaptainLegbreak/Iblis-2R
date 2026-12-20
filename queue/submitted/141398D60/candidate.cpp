struct Node_141398A80
{
    Node_141398A80* pLeft;
    Node_141398A80* pParent;
    Node_141398A80* pRight;
    char nColor;
    char bIsNil;
};

struct TreeVal_141398D60
{
    Node_141398A80* pHead;              // 0x00
    unsigned long long nSize;           // 0x08

    void RotateLeft(Node_141398A80* pWhere);
    void RotateRight(Node_141398A80* pWhere);
};

struct TreeId_141398D60
{
    Node_141398A80* pParent;            // 0x00
    int nChild;                         // 0x08  0: right, 1: left
};

inline void TreeVal_141398D60::RotateLeft(Node_141398A80* pWhere)
{
    Node_141398A80* pNode = pWhere->pRight;
    pWhere->pRight = pNode->pLeft;
    if (!pNode->pLeft->bIsNil)
        pNode->pLeft->pParent = pWhere;
    pNode->pParent = pWhere->pParent;
    if (pWhere == pHead->pParent)
        pHead->pParent = pNode;
    else if (pWhere == pWhere->pParent->pLeft)
        pWhere->pParent->pLeft = pNode;
    else
        pWhere->pParent->pRight = pNode;
    pNode->pLeft = pWhere;
    pWhere->pParent = pNode;
}

inline void TreeVal_141398D60::RotateRight(Node_141398A80* pWhere)
{
    Node_141398A80* pNode = pWhere->pLeft;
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

// Links pNew under loc.pParent on the given side and rebalances the red-black tree (colour 0 red, 1 black).
// 0x0000000141398D60
Node_141398A80* sub_0000000141398D60(TreeVal_141398D60* pTree, TreeId_141398D60 loc, Node_141398A80* pNew)
{
    ++pTree->nSize;
    Node_141398A80* const pHead = pTree->pHead;
    pNew->pParent = loc.pParent;
    if (loc.pParent == pHead)
    {
        pHead->pLeft = pNew;
        pHead->pParent = pNew;
        pHead->pRight = pNew;
        pNew->nColor = 1;
        return pNew;
    }
    if (loc.nChild == 0)
    {
        loc.pParent->pRight = pNew;
        if (loc.pParent == pHead->pRight)
            pHead->pRight = pNew;
    }
    else
    {
        loc.pParent->pLeft = pNew;
        if (loc.pParent == pHead->pLeft)
            pHead->pLeft = pNew;
    }
    for (Node_141398A80* pNode = pNew; pNode->pParent->nColor == 0;)
    {
        if (pNode->pParent == pNode->pParent->pParent->pLeft)
        {
            Node_141398A80* const pSibling = pNode->pParent->pParent->pRight;
            if (pSibling->nColor == 0)
            {
                pNode->pParent->nColor = 1;
                pSibling->nColor = 1;
                pNode->pParent->pParent->nColor = 0;
                pNode = pNode->pParent->pParent;
            }
            else
            {
                if (pNode == pNode->pParent->pRight)
                {
                    pNode = pNode->pParent;
                    pTree->RotateLeft(pNode);
                }
                pNode->pParent->nColor = 1;
                pNode->pParent->pParent->nColor = 0;
                pTree->RotateRight(pNode->pParent->pParent);
            }
        }
        else
        {
            Node_141398A80* const pSibling = pNode->pParent->pParent->pLeft;
            if (pSibling->nColor == 0)
            {
                pNode->pParent->nColor = 1;
                pSibling->nColor = 1;
                pNode->pParent->pParent->nColor = 0;
                pNode = pNode->pParent->pParent;
            }
            else
            {
                if (pNode == pNode->pParent->pLeft)
                {
                    pNode = pNode->pParent;
                    pTree->RotateRight(pNode);
                }
                pNode->pParent->nColor = 1;
                pNode->pParent->pParent->nColor = 0;
                pTree->RotateLeft(pNode->pParent->pParent);
            }
        }
    }
    pHead->pParent->nColor = 1;
    return pNew;
}
