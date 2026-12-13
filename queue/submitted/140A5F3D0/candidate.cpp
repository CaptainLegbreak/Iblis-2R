struct _RTL_SRWLOCK
{
    void* Ptr;
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140A5F3D0_Table
{
    char aUnk00[0x48];
    _RTL_SRWLOCK tLock;   // 0x48
};

void sub_0000000140A5EF40(sub_0000000140A5F3D0_Table* pTable, void* pItem, int nKey);   // 0x0000000140A5EF40

struct sub_0000000140A5F3D0_Guard
{
    _RTL_SRWLOCK* pLock;
    explicit sub_0000000140A5F3D0_Guard(_RTL_SRWLOCK* pTarget) : pLock(pTarget) { AcquireSRWLockExclusive(pLock); }
    ~sub_0000000140A5F3D0_Guard() { ReleaseSRWLockExclusive(pLock); }
};

// 0x0000000140A5F3D0
void sub_0000000140A5F3D0(void* pItem, int nKey, sub_0000000140A5F3D0_Table* pTable)
{
    sub_0000000140A5F3D0_Guard tGuard(&pTable->tLock);
    sub_0000000140A5EF40(pTable, pItem, nKey);
}
