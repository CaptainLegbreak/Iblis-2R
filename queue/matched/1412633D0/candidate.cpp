void sub_00000001414E8158(void* pMemory);   // 0x00000001414E8158
// iblis: differs the CRT free takes the block to release
struct Node_1412633D0
{
    Node_1412633D0* pNext;                       // 0x00
};
struct Owner_1412633D0
{
    char pad000[0x40];
    Node_1412633D0* pFirstA;                     // 0x40
    Node_1412633D0* pFirstB;                     // 0x48
};
inline void FreeList_1412633D0(Node_1412633D0* pNode)
{
    while (pNode)
    {
        Node_1412633D0* pFree = pNode;
        pNode = pNode->pNext;
        sub_00000001414E8158(pFree);
    }
}

// Frees both lists, then the owner.
// 0x00000001412633D0
void sub_00000001412633D0(Owner_1412633D0* pOwner)
{
    FreeList_1412633D0(pOwner->pFirstA);
    FreeList_1412633D0(pOwner->pFirstB);
    sub_00000001414E8158(pOwner);
}
