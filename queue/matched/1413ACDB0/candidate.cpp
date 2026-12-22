typedef unsigned int uint32_t;

struct D2FileTimeStrc
{
    uint32_t dwLowDateTime;                 // 0x00
    uint32_t dwHighDateTime;                // 0x04
};

typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pFileTime);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40

union LargeTime_1413ACDB0
{
    struct
    {
        uint32_t nLow;
        uint32_t nHigh;
    };
    long long nQuad;
};

struct State_14131F280;
struct Handle_14131F280
{
    State_14131F280* pState;
    void* p08;

    unsigned long long* Restart();   // 0x000000014131F280
};
struct State_14131F6C0;
struct Handle_14131F6C0
{
    State_14131F6C0* pState;
    void* p08;

    int* Advance(const int* pStep);   // 0x000000014131F6C0
};

// Milliseconds since 1970.
inline unsigned int GetTimeMs()
{
    D2FileTimeStrc tFileTime;
    g_0000000141D1CA40(&tFileTime);
    LargeTime_1413ACDB0 tTime;
    tTime.nHigh = tFileTime.dwHighDateTime;
    tTime.nLow = tFileTime.dwLowDateTime;
    return (unsigned int)((tTime.nQuad * 100 - (long long)(116444736000000000ull * 100)) / 1000000);
}

struct Lock_1413ACDB0
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};

struct Queue_1413ACDB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool RunOne();
};

struct Guard_1413ACDB0
{
    Lock_1413ACDB0* pLock;
    Guard_1413ACDB0(Lock_1413ACDB0* p) : pLock(p) { pLock->Enter(0); }
    ~Guard_1413ACDB0() { pLock->Leave(); }
};

struct Service_1413ACDB0
{
    void* pVtbl;                            // 0x00
    char aLock[0xE8];                       // 0x08
    Queue_1413ACDB0* pQueue;                // 0xF0
    char padF8[0x70];
    bool bRunning;                          // 0x168
    Handle_14131F280 tRuns;                 // 0x170
    Handle_14131F280 tPolls;                // 0x180
    Handle_14131F6C0 tTime;                 // 0x190

    void Run(unsigned int nBudget);
};

// Runs queued work until there is none left or the time budget (milliseconds) is spent, and counts the time.
// 0x00000001413ACDB0
void Service_1413ACDB0::Run(unsigned int nBudget)
{
    Guard_1413ACDB0 tGuard(reinterpret_cast<Lock_1413ACDB0*>(aLock));
    tRuns.Restart();
    bRunning = true;
    unsigned int nNow = GetTimeMs();
    const unsigned int nStart = nNow;
    const unsigned int nEnd = nNow + nBudget;
    while (pQueue->RunOne() && nNow < nEnd)
    {
        tPolls.Restart();
        nNow = GetTimeMs();
    }
    {
        int nSpent = nNow - nStart;
        tTime.Advance(&nSpent);
    }
    bRunning = false;
}
