// Runs the transfer handles once, timed and under the owner's lock ("ProcessHandles" names the scope): the body of
// 0x141465C60 inlined, returning what the last step 0x141465320 reports.
struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int sub_0000000140AFF500(void* pMulti, int* pRunning);   // 0x0000000140AFF500
int sub_000000014144F570();   // 0x000000014144F570

struct IClock_14145DDA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void GetTime(void* pOutTime);
};

struct ScopedTimer_141456050
{
    void* pStat;                // +0x00
    IClock_14145DDA0* pClock;   // +0x08
    long long nTime0;           // +0x10

    ScopedTimer_141456050(void* pInStat, IClock_14145DDA0* pInClock)
    {
        pClock = pInClock;
        pStat = pInStat;
        pClock->GetTime(&nTime0);
    }

    ~ScopedTimer_141456050();   // 0x0000000141456050
};

struct Owner_141465320
{
    void* pVtbl;                            // 0x00
    void* pMulti;                           // 0x08
    char aPad010[0x650];
    char aLock[8];                          // 0x660
    IClock_14145DDA0* pClock;               // 0x668
    char aPad670[8];
    char aStat[0x10];                       // 0x678

    bool sub_0000000141465320();   // 0x0000000141465320
};
void sub_0000000141465D30(Owner_141465320* pOwner);   // 0x0000000141465D30

inline bool ProcessHandles(Owner_141465320* pOwner)
{
    int nRunning = 0;
    String_14007A040 tScope;
    sub_000000014005CDB0((String_1400357E0*)&tScope, "ProcessHandles", 14);
    if (sub_0000000140AFF500(pOwner->pMulti, &nRunning) && sub_000000014144F570())
        sub_000000014144F570();
    if (!tScope.bLocal)
    {
        char* pData = tScope.pData;
        sub_0000000140B3AC60()->Free(pData);
    }
    sub_0000000141465D30(pOwner);
    return pOwner->sub_0000000141465320();
}

// 0x0000000141450B50
bool sub_0000000141450B50(Owner_141465320* pOwner)
{
    ScopedTimer_141456050 tTimer(pOwner->aStat, pOwner->pClock);
    _RTL_SRWLOCK* pLock = reinterpret_cast<_RTL_SRWLOCK*>(pOwner->aLock);
    AcquireSRWLockExclusive(pLock);
    bool bResult = ProcessHandles(pOwner);
    ReleaseSRWLockExclusive(pLock);
    return bResult;
}
