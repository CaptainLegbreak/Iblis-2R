// At exit: erases every node of the global tree, then frees its 0x58-byte head node.
struct Node_141441200
{
    Node_141441200* pLeft;
    Node_141441200* pParent;   // 0x08: the root, on the head node
};
struct Tree_14154D2B0
{
    Node_141441200* pHead;
};

void sub_0000000141441200(void* pTree, void* pHead, Node_141441200* pNode);   // 0x0000000141441200
void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes);   // 0x0000000140752EC0
extern Tree_14154D2B0 g_0000000141DCE7F0;   // 0x0000000141DCE7F0

// 0x000000014154D2B0
void sub_000000014154D2B0()
{
    sub_0000000141441200(&g_0000000141DCE7F0, (void*)&g_0000000141DCE7F0, g_0000000141DCE7F0.pHead->pParent);
    sub_0000000140752EC0(g_0000000141DCE7F0.pHead, 0x58);
}
