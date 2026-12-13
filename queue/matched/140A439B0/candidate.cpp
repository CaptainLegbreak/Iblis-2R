struct _RTL_SRWLOCK { void* Ptr; };

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct LockGuard_140A439B0
{
    _RTL_SRWLOCK* pLock;
    LockGuard_140A439B0(_RTL_SRWLOCK* pNewLock) : pLock(pNewLock) { AcquireSRWLockExclusive(pLock); }
    ~LockGuard_140A439B0() { ReleaseSRWLockExclusive(pLock); }
};

struct Inner_140A439B0
{
    unsigned char aUnknown00[0x28];
    void* pTable;                       // 0x28
};

struct Owner_140A439B0
{
    unsigned char aUnknown00[0x20];
    Inner_140A439B0* pInner;            // 0x20
    unsigned char aUnknown28[8];
    _RTL_SRWLOCK lock;                  // 0x30
    unsigned char aUnknown38[0x4D8 - 0x38];
    bool bPending;                      // 0x4D8
};

struct Request_140A439B0
{
    void* pUnknown00;
    unsigned char aKey[8];              // 0x08
};

void sub_0000000140A47090(Owner_140A439B0* pOwner);   // 0x0000000140A47090
bool sub_0000000140A18970(void* pTable, void* pKey);   // 0x0000000140A18970

// 0x0000000140A439B0
bool sub_0000000140A439B0(Owner_140A439B0* pOwner, Request_140A439B0* pRequest)
{
    if (pOwner->bPending)
        sub_0000000140A47090(pOwner);
    LockGuard_140A439B0 tGuard(&pOwner->lock);
    return sub_0000000140A18970(pOwner->pInner->pTable, pRequest->aKey);
}
