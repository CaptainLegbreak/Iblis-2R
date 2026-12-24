struct Node_1414A92F0
{
    Node_1414A92F0* pLeft;      // 0x00
    Node_1414A92F0* pParent;    // 0x08
    Node_1414A92F0* pRight;     // 0x10
    char nColor;                // 0x18
    char bIsNil;                // 0x19
};

struct Iterator_1414A92F0
{
    Node_1414A92F0* pNode;
};

// Moves a tree iterator to the next node in order and returns it.
// 0x00000001414A92F0
Iterator_1414A92F0* sub_00000001414A92F0(Iterator_1414A92F0* pThis)
{
    if (pThis->pNode->pRight->bIsNil)
    {
        Node_1414A92F0* pParent;
        while (!(pParent = pThis->pNode->pParent)->bIsNil && pThis->pNode == pParent->pRight)
            pThis->pNode = pParent;
        pThis->pNode = pParent;
    }
    else
    {
        Node_1414A92F0* pNode = pThis->pNode->pRight;
        while (!pNode->pLeft->bIsNil)
            pNode = pNode->pLeft;
        pThis->pNode = pNode;
    }
    return pThis;
}
