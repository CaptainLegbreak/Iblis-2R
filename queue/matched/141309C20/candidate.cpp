struct Node_141309C20
{
    Node_141309C20* pLeft;
    Node_141309C20* pParent;
    Node_141309C20* pRight;
    char nColor;
    char bIsNil;
};

void sub_0000000140752EC0(void* pMemory, unsigned long long nSize);   // 0x0000000140752EC0

// 0x0000000141309C20
void sub_0000000141309C20(void* pTree, void* pHead, Node_141309C20* pNode)
{
    while (!pNode->bIsNil)
    {
        sub_0000000141309C20(pTree, pHead, pNode->pRight);
        Node_141309C20* pErase = pNode;
        pNode = pNode->pLeft;
        sub_0000000140752EC0(pErase, 0x30);
    }
}
