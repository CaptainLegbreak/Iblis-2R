// Source by chat 2r-uct3 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
struct Object_0000000140C18100
{
    void* p00;
    Object_0000000140C18100* pRight;                     // 0x08
    Object_0000000140C18100* pLeft;                      // 0x10
};

void sub_0000000140C18100(void* pAllocator, Object_0000000140C18100* pNode);   // 0x0000000140C18100

// 0x0000000140C180B0
void sub_0000000140C180B0(void* pTree, Object_0000000140C18100* pNode)
{
    while (pNode)
    {
        sub_0000000140C180B0(pTree, pNode->pRight);
        Object_0000000140C18100* pNext = pNode->pLeft;
        sub_0000000140C18100(nullptr, pNode);
        pNode = pNext;
    }
}
