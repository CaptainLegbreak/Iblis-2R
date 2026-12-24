struct Node_140876E90
{
    Node_140876E90* pParent;             // 0x00
    Node_140876E90* pLeft;               // 0x08
    Node_140876E90* pRight;              // 0x10
};

extern Node_140876E90* g_0000000141C1DA30;   // 0x0000000141C1DA30

// Rotates the tree around pNode: its right child takes its place.
// 0x0000000140876EF0
void sub_0000000140876EF0(void* pTree, Node_140876E90* pNode)
{
    Node_140876E90* pChild = pNode->pRight;
    pNode->pRight = pChild->pLeft;
    if (pChild->pLeft)
        pChild->pLeft->pParent = pNode;

    pChild->pParent = pNode->pParent;
    if (pNode == g_0000000141C1DA30)
        g_0000000141C1DA30 = pChild;
    else if (pNode == pNode->pParent->pLeft)
        pNode->pParent->pLeft = pChild;
    else
        pNode->pParent->pRight = pChild;

    pChild->pLeft = pNode;
    pNode->pParent = pChild;
}
