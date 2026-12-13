struct Node_1408E8320
{
    Node_1408E8320* pParent;             // 0x00
    Node_1408E8320* pLeft;               // 0x08
    Node_1408E8320* pRight;              // 0x10
};

extern Node_1408E8320* g_0000000141D0CC00;   // 0x0000000141D0CC00

// Rotates the tree around pNode: its right child takes its place.
// 0x00000001408E8320
void sub_00000001408E8320(void* pTree, Node_1408E8320* pNode)
{
    Node_1408E8320* pChild = pNode->pRight;
    pNode->pRight = pChild->pLeft;
    if (pChild->pLeft)
        pChild->pLeft->pParent = pNode;

    pChild->pParent = pNode->pParent;
    if (pNode == g_0000000141D0CC00)
        g_0000000141D0CC00 = pChild;
    else if (pNode == pNode->pParent->pLeft)
        pNode->pParent->pLeft = pChild;
    else
        pNode->pParent->pRight = pChild;

    pChild->pLeft = pNode;
    pNode->pParent = pChild;
}
