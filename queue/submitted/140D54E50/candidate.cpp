// Source by chat 2r-uct3 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
struct Node_140D54EA0
{
    void* p00;
    Node_140D54EA0* pRight;                     // 0x08
    Node_140D54EA0* pLeft;                      // 0x10
};

void sub_0000000140D54EA0(void* pAllocator, Node_140D54EA0* pNode);   // 0x0000000140D54EA0

// 0x0000000140D54E50
void sub_0000000140D54E50(void* pTree, Node_140D54EA0* pNode)
{
    while (pNode)
    {
        sub_0000000140D54E50(pTree, pNode->pRight);
        Node_140D54EA0* pNext = pNode->pLeft;
        sub_0000000140D54EA0(nullptr, pNode);
        pNode = pNext;
    }
}
