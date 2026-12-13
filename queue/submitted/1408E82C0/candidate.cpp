struct Node_1408E82C0
{
    Node_1408E82C0* pParent;             // 0x00
    Node_1408E82C0* pLeft;               // 0x08
    Node_1408E82C0* pRight;              // 0x10
};

extern Node_1408E82C0* g_0000000141D0CC00;   // 0x0000000141D0CC00

// Rotates the tree around pNode: its left child takes its place.
// 0x00000001408E82C0
void sub_00000001408E82C0(void* pTree, Node_1408E82C0* pNode)
{
    Node_1408E82C0* pChild = pNode->pLeft;
    pNode->pLeft = pChild->pRight;
    if (pChild->pRight)
        pChild->pRight->pParent = pNode;

    pChild->pParent = pNode->pParent;
    if (pNode == g_0000000141D0CC00)
        g_0000000141D0CC00 = pChild;
    else if (pNode == pNode->pParent->pRight)
        pNode->pParent->pRight = pChild;
    else
        pNode->pParent->pLeft = pChild;

    pChild->pRight = pNode;
    pNode->pParent = pChild;
}
