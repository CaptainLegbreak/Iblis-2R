// Destructor of the timing scope: reads the clock again and folds the elapsed time into the owner's running mean under its lock.

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Token_1414EC340
{
    long long p0;
    long long p8;
};

struct Time_1414E4680
{
    long long nTicks;
};

struct Lockable_1414EC340
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Time_1414E4680* Acquire(Time_1414E4680* pTime);
};

struct Stat_1414E4680
{
    _RTL_SRWLOCK tLock;             // 0x00
    double dMean;                   // 0x08
    unsigned long long nCount;      // 0x10
};

struct Scope_1414EC340
{
    void* pOwner;                       // 0x00
    Lockable_1414EC340* pLockable;      // 0x08
    Token_1414EC340 tToken;             // 0x10
    ~Scope_1414EC340();
};

// 0x00000001414E4680
Scope_1414EC340::~Scope_1414EC340()
{
    Stat_1414E4680* pStat = (Stat_1414E4680*)pOwner;
    Time_1414E4680 tNow;
    long long nElapsed = pLockable->Acquire(&tNow)->nTicks;
    nElapsed -= tToken.p0;
    AcquireSRWLockExclusive(&pStat->tLock);
    ++pStat->nCount;
    pStat->dMean = ((double)nElapsed - pStat->dMean) / (double)pStat->nCount + pStat->dMean;
    ReleaseSRWLockExclusive(&pStat->tLock);
}
