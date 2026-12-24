struct Node_1414B22D0
{
    Node_1414B22D0* pLeft;
    Node_1414B22D0* pParent;
    Node_1414B22D0* pRight;
    char nColor;
    char bIsNil;
};

struct Tree_1414B22D0
{
    Node_1414B22D0* pHead;
};

// 0x00000001414B22D0
void sub_00000001414B22D0(Tree_1414B22D0* pTree, Node_1414B22D0* pWhere)
{
    Node_1414B22D0* pPivot = pWhere->pRight;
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
