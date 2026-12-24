struct Node_1407B2B90
{
    Node_1407B2B90* pParent;
    Node_1407B2B90* pLeft;                  // 0x08
    Node_1407B2B90* pRight;                 // 0x10
    bool bFree;                             // 0x18
};

// 0x00000001407B2B90
void sub_00000001407B2B90(void* pTree, Node_1407B2B90* pNode)
{
    while (pNode)
    {
        sub_00000001407B2B90(pTree, pNode->pLeft);
        Node_1407B2B90* pNext = pNode->pRight;
        pNode->pRight = nullptr;
        pNode->pLeft = nullptr;
        pNode->pParent = nullptr;
        pNode->bFree = true;
        pNode = pNext;
    }
}
