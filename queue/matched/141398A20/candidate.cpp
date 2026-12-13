struct Node_141398A20
{
    Node_141398A20* pLeft;
    Node_141398A20* pParent;
    Node_141398A20* pRight;
    char nColor;
    char bIsNil;
};

void sub_00000001407C3A90(void* pMemory, unsigned long long nSize);   // 0x00000001407C3A90

// 0x0000000141398A20
void sub_0000000141398A20(void* pTree, void* pHead, Node_141398A20* pNode)
{
    while (!pNode->bIsNil)
    {
        sub_0000000141398A20(pTree, pHead, pNode->pRight);
        Node_141398A20* pErase = pNode;
        pNode = pNode->pLeft;
        sub_00000001407C3A90(pErase, 0x28);
    }
}
