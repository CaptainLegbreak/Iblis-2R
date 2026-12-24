struct _RTL_SRWLOCK
{
    void* Ptr;
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_00000001409EC690_Table
{
    char aUnk00[0x48];
    _RTL_SRWLOCK tLock;   // 0x48
};

void sub_00000001409EC200(sub_00000001409EC690_Table* pTable, void* pItem, int nKey);   // 0x00000001409EC200

struct sub_00000001409EC690_Guard
{
    _RTL_SRWLOCK* pLock;
    explicit sub_00000001409EC690_Guard(_RTL_SRWLOCK* pTarget) : pLock(pTarget) { AcquireSRWLockExclusive(pLock); }
    ~sub_00000001409EC690_Guard() { ReleaseSRWLockExclusive(pLock); }
};

// 0x00000001409EC690
void sub_00000001409EC690(void* pItem, int nKey, sub_00000001409EC690_Table* pTable)
{
    sub_00000001409EC690_Guard tGuard(&pTable->tLock);
    sub_00000001409EC200(pTable, pItem, nKey);
}
