struct Node_141537930
{
    Node_141537930* pLeft;      // 0x00
    Node_141537930* pParent;    // 0x08
    Node_141537930* pRight;     // 0x10
    char nColor;                // 0x18
    char bIsNil;                // 0x19
};

struct Iterator_141537930
{
    Node_141537930* pNode;
};

// Moves a tree iterator to the next node in order and returns it.
// 0x0000000141537930
Iterator_141537930* sub_0000000141537930(Iterator_141537930* pThis)
{
    if (pThis->pNode->pRight->bIsNil)
    {
        Node_141537930* pParent;
        while (!(pParent = pThis->pNode->pParent)->bIsNil && pThis->pNode == pParent->pRight)
            pThis->pNode = pParent;
        pThis->pNode = pParent;
    }
    else
    {
        Node_141537930* pNode = pThis->pNode->pRight;
        while (!pNode->pLeft->bIsNil)
            pNode = pNode->pLeft;
        pThis->pNode = pNode;
    }
    return pThis;
}
