struct sub_0000000140D54E50_Node
{
    void* p00;
    sub_0000000140D54E50_Node* pRight;                     // 0x08
    sub_0000000140D54E50_Node* pLeft;                      // 0x10
};

void sub_0000000140D54EA0(void* pAllocator, sub_0000000140D54E50_Node* pNode);   // 0x0000000140D54EA0

// 0x0000000140D54E50
void sub_0000000140D54E50(void* pTree, sub_0000000140D54E50_Node* pNode)
{
    while (pNode)
    {
        sub_0000000140D54E50(pTree, pNode->pRight);
        sub_0000000140D54E50_Node* pNext = pNode->pLeft;
        sub_0000000140D54EA0(nullptr, pNode);
        pNode = pNext;
    }
}
