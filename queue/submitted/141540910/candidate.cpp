struct Node_141540910
{
    Node_141540910* pLeft;
    Node_141540910* pParent;
    Node_141540910* pRight;
    char nColor;
    char bIsNil;
};

struct Tree_141540910
{
    Node_141540910* pHead;
};

// 0x0000000141540910
void sub_0000000141540910(Tree_141540910* pTree, Node_141540910* pWhere)
{
    Node_141540910* pPivot = pWhere->pRight;
    pWhere->pRight = pPivot->pLeft;
    if (!pPivot->pLeft->bIsNil)
        pPivot->pLeft->pParent = pWhere;
    pPivot->pParent = pWhere->pParent;
    if (pWhere == pTree->pHead->pParent)
        pTree->pHead->pParent = pPivot;
    else if (pWhere == pWhere->pParent->pLeft)
        pWhere->pParent->pLeft = pPivot;
    else
        pWhere->pParent->pRight = pPivot;
    pPivot->pLeft = pWhere;
    pWhere->pParent = pPivot;
}
