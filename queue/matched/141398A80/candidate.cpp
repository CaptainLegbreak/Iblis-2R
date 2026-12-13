struct Node_141398A80
{
    Node_141398A80* pLeft;
    Node_141398A80* pParent;
    Node_141398A80* pRight;
    char nColor;
    char bIsNil;
};

void sub_00000001407C3A90(void* pMemory, unsigned long long nSize);   // 0x00000001407C3A90

// 0x0000000141398A80
void sub_0000000141398A80(void* pTree, void* pHead, Node_141398A80* pNode)
{
    while (!pNode->bIsNil)
    {
        sub_0000000141398A80(pTree, pHead, pNode->pRight);
        Node_141398A80* pErase = pNode;
        pNode = pNode->pLeft;
        sub_00000001407C3A90(pErase, 0x30);
    }
}
