// Source by chat 2r-uct3 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
struct Node_140CD0C40
{
    void* p00;
    Node_140CD0C40* pRight;                     // 0x08
    Node_140CD0C40* pLeft;                      // 0x10
};

void sub_0000000140CD0C40(void* pAllocator, Node_140CD0C40* pNode);   // 0x0000000140CD0C40

// 0x0000000140CD0BF0
void sub_0000000140CD0BF0(void* pTree, Node_140CD0C40* pNode)
{
    while (pNode)
    {
        sub_0000000140CD0BF0(pTree, pNode->pRight);
        Node_140CD0C40* pNext = pNode->pLeft;
        sub_0000000140CD0C40(nullptr, pNode);
        pNode = pNext;
    }
}
