struct sub_0000000140C180B0_Node
{
    void* p00;
    sub_0000000140C180B0_Node* pRight;                     // 0x08
    sub_0000000140C180B0_Node* pLeft;                      // 0x10
};

void sub_0000000140C18100(void* pAllocator, sub_0000000140C180B0_Node* pNode);   // 0x0000000140C18100

// 0x0000000140C180B0
void sub_0000000140C180B0(void* pTree, sub_0000000140C180B0_Node* pNode)
{
    while (pNode)
    {
        sub_0000000140C180B0(pTree, pNode->pRight);
        sub_0000000140C180B0_Node* pNext = pNode->pLeft;
        sub_0000000140C18100(nullptr, pNode);
        pNode = pNext;
    }
}
