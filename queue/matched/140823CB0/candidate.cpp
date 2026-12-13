struct Node_140823CB0
{
    Node_140823CB0* pParent;
    Node_140823CB0* pLeft;                  // 0x08
    Node_140823CB0* pRight;                 // 0x10
    bool bFree;                             // 0x18
};

// 0x0000000140823CB0
void sub_0000000140823CB0(void* pTree, Node_140823CB0* pNode)
{
    while (pNode)
    {
        sub_0000000140823CB0(pTree, pNode->pLeft);
        Node_140823CB0* pNext = pNode->pRight;
        pNode->pRight = nullptr;
        pNode->pLeft = nullptr;
        pNode->pParent = nullptr;
        pNode->bFree = true;
        pNode = pNext;
    }
}
