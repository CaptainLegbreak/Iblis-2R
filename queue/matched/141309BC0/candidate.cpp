struct Node_141309BC0
{
    Node_141309BC0* pLeft;
    Node_141309BC0* pParent;
    Node_141309BC0* pRight;
    char nColor;
    char bIsNil;
};

void sub_0000000140752EC0(void* pMemory, unsigned long long nSize);   // 0x0000000140752EC0

// 0x0000000141309BC0
void sub_0000000141309BC0(void* pTree, void* pHead, Node_141309BC0* pNode)
{
    while (!pNode->bIsNil)
    {
        sub_0000000141309BC0(pTree, pHead, pNode->pRight);
        Node_141309BC0* pErase = pNode;
        pNode = pNode->pLeft;
        sub_0000000140752EC0(pErase, 0x28);
    }
}
