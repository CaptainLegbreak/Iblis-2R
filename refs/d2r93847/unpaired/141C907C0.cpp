// Compiler-made atexit destructor of a global tree, written as a plain function: erase from the root, then the lock.

struct D2LogLockStrc;

struct sub_0000000141C907C0_Tree
{
    void* pRoot;                                     // +0x00
};

void sub_0000000140ED43B0(sub_0000000141C907C0_Tree* pTree, void* pNode);   // 0x0000000140ED43B0
void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20
extern sub_0000000141C907C0_Tree g_0000000143557C50;   // 0x0000000143557C50
extern D2LogLockStrc g_0000000143557C48;   // 0x0000000143557C48

// 0x0000000141C907C0
void sub_0000000141C907C0()
{
    sub_0000000140ED43B0(&g_0000000143557C50, g_0000000143557C50.pRoot);
    sub_0000000140078D20_DeleteLock(&g_0000000143557C48);
}
