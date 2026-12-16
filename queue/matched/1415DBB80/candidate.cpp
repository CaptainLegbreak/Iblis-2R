// At exit: erases every node of the global tree, then frees its 0x58-byte head node.
struct Node_1415DBB80
{
    Node_1415DBB80* pLeft;
    Node_1415DBB80* pParent;   // 0x08: the root, on the head node
};
struct Tree_1415DBB80
{
    Node_1415DBB80* pHead;
};

void sub_00000001414CF830(void* pAllocator, Tree_1415DBB80* pTree, Node_1415DBB80* pRoot);   // 0x00000001414CF830
void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes);   // 0x00000001407C3A90
extern Tree_1415DBB80 g_0000000141EBDAC8;   // 0x0000000141EBDAC8

// 0x00000001415DBB80
void sub_00000001415DBB80()
{
    sub_00000001414CF830(&g_0000000141EBDAC8, &g_0000000141EBDAC8, g_0000000141EBDAC8.pHead->pParent);
    sub_00000001407C3A90(g_0000000141EBDAC8.pHead, 0x58);
}
