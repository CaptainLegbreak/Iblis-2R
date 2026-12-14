struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Node_1403BB6B0 {
    Node_1403BB6B0* pNext;
};

struct Owner_1403BB6B0 {
    char pad0[0x168];
    Node_1403BB6B0* pHead;
    Node_1403BB6B0* pTail;
};

void sub_0000000140BC8180(void* pPool, char* pNode);   // 0x0000000140BC8180
extern char g_0000000141E156B0[];   // 0x0000000141E156B0
extern _RTL_SRWLOCK g_0000000141E15748;   // 0x0000000141E15748

// 0x00000001403BB6B0
void sub_00000001403BB6B0(Owner_1403BB6B0* p)
{
    Node_1403BB6B0* n = p->pHead;
    if (!n)
        return;
    do {
        Node_1403BB6B0* cur = n;
        n = n->pNext;
        AcquireSRWLockExclusive(&g_0000000141E15748);
        sub_0000000140BC8180(g_0000000141E156B0, reinterpret_cast<char*>(cur));
        ReleaseSRWLockExclusive(&g_0000000141E15748);
    } while (n);
    p->pTail = 0;
    p->pHead = 0;
}
