// Compiler-made atexit destructor of a global tree, written as a plain function: erase from the root, then the lock.

struct D2LogLockStrc;

struct sub_0000000141C90520_Tree
{
    void* pRoot;                                     // +0x00
};

void sub_0000000140ED42D0(sub_0000000141C90520_Tree* pTree, void* pNode);   // 0x0000000140ED42D0
void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20
extern sub_0000000141C90520_Tree g_0000000143557B18;   // 0x0000000143557B18
extern D2LogLockStrc g_0000000143557B10;   // 0x0000000143557B10

// 0x0000000141C90520
void sub_0000000141C90520()
{
    sub_0000000140ED42D0(&g_0000000143557B18, g_0000000143557B18.pRoot);
    sub_0000000140078D20_DeleteLock(&g_0000000143557B10);
}
