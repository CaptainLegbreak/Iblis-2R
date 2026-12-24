// Destructor of the timing scope: reads the clock again and folds the elapsed time into the owner's running mean under its lock.

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Token_14145DD10
{
    long long p0;
    long long p8;
};

struct Time_141456050
{
    long long nTicks;
};

struct Lockable_14145DD10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Time_141456050* Acquire(Time_141456050* pTime);
};

struct Stat_141456050
{
    _RTL_SRWLOCK tLock;             // 0x00
    double dMean;                   // 0x08
    unsigned long long nCount;      // 0x10
};

struct Scope_14145DD10
{
    void* pOwner;                       // 0x00
    Lockable_14145DD10* pLockable;      // 0x08
    Token_14145DD10 tToken;             // 0x10
    ~Scope_14145DD10();
};

// 0x0000000141456050
Scope_14145DD10::~Scope_14145DD10()
{
    Stat_141456050* pStat = (Stat_141456050*)pOwner;
    Time_141456050 tNow;
    long long nElapsed = pLockable->Acquire(&tNow)->nTicks;
    nElapsed -= tToken.p0;
    AcquireSRWLockExclusive(&pStat->tLock);
    ++pStat->nCount;
    pStat->dMean = ((double)nElapsed - pStat->dMean) / (double)pStat->nCount + pStat->dMean;
    ReleaseSRWLockExclusive(&pStat->tLock);
}
