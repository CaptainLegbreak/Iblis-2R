struct _RTL_SRWLOCK { void* Ptr; };

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct LockGuard_1409D0CC0
{
    _RTL_SRWLOCK* pLock;
    LockGuard_1409D0CC0(_RTL_SRWLOCK* pNewLock) : pLock(pNewLock) { AcquireSRWLockExclusive(pLock); }
    ~LockGuard_1409D0CC0() { ReleaseSRWLockExclusive(pLock); }
};

struct Inner_1409D0CC0
{
    unsigned char aUnknown00[0x28];
    void* pTable;                       // 0x28
};

struct Worker_00000001409D43A0
{
    void WaitAll();   // 0x00000001409D43A0
    unsigned char aUnknown00[0x20];
    Inner_1409D0CC0* pInner;            // 0x20
    unsigned char aUnknown28[8];
    _RTL_SRWLOCK lock;                  // 0x30
    unsigned char aUnknown38[0x4D8 - 0x38];
    bool bPending;                      // 0x4D8
};

struct Request_1409D0CC0
{
    void* pUnknown00;
    unsigned char aKey[8];              // 0x08
};

bool sub_00000001409A5D60(void* pTable, void* pKey);   // 0x00000001409A5D60

// 0x00000001409D0CC0
bool sub_00000001409D0CC0(Worker_00000001409D43A0* pOwner, Request_1409D0CC0* pRequest)
{
    if (pOwner->bPending)
        pOwner->WaitAll();
    LockGuard_1409D0CC0 tGuard(&pOwner->lock);
    return sub_00000001409A5D60(pOwner->pInner->pTable, pRequest->aKey);
}
