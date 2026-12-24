// Source by chat 2r-uct3 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
struct Object_0000000140B9D430
{
    void* p00;
    Object_0000000140B9D430* pRight;                     // 0x08
    Object_0000000140B9D430* pLeft;                      // 0x10
};

void sub_0000000140B9D430(void* pAllocator, Object_0000000140B9D430* pNode);   // 0x0000000140B9D430

// 0x0000000140B9D3E0
void sub_0000000140B9D3E0(void* pTree, Object_0000000140B9D430* pNode)
{
    while (pNode)
    {
        sub_0000000140B9D3E0(pTree, pNode->pRight);
        Object_0000000140B9D430* pNext = pNode->pLeft;
        sub_0000000140B9D430(nullptr, pNode);
        pNode = pNext;
    }
}
