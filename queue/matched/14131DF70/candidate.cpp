typedef unsigned int uint32_t;

struct D2FileTimeStrc
{
    uint32_t dwLowDateTime;                 // 0x00
    uint32_t dwHighDateTime;                // 0x04
};

typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pFileTime);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868

union LargeTime_14131DF70
{
    struct
    {
        uint32_t nLow;
        uint32_t nHigh;
    };
    long long nQuad;
};

struct State_141298CD0;
struct Handle_141298CD0
{
    State_141298CD0* pState;
    void* p08;

    unsigned long long* Restart();   // 0x0000000141298CD0
};
struct State_141299110;
struct Handle_141299110
{
    State_141299110* pState;
    void* p08;

    int* Advance(const int* pStep);   // 0x0000000141299110
};

// Milliseconds since 1970.
inline unsigned int GetTimeMs()
{
    D2FileTimeStrc tFileTime;
    g_0000000141C2D868(&tFileTime);
    LargeTime_14131DF70 tTime;
    tTime.nHigh = tFileTime.dwHighDateTime;
    tTime.nLow = tFileTime.dwLowDateTime;
    return (unsigned int)((tTime.nQuad * 100 - (long long)(116444736000000000ull * 100)) / 1000000);
}

struct Lock_14131DF70
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};

struct Queue_14131DF70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool RunOne();
};

struct Guard_14131DF70
{
    Lock_14131DF70* pLock;
    Guard_14131DF70(Lock_14131DF70* p) : pLock(p) { pLock->Enter(0); }
    ~Guard_14131DF70() { pLock->Leave(); }
};

struct Service_14131DF70
{
    void* pVtbl;                            // 0x00
    char aLock[0xE8];                       // 0x08
    Queue_14131DF70* pQueue;                // 0xF0
    char padF8[0x70];
    bool bRunning;                          // 0x168
    Handle_141298CD0 tRuns;                 // 0x170
    Handle_141298CD0 tPolls;                // 0x180
    Handle_141299110 tTime;                 // 0x190

    void Run(unsigned int nBudget);
};

// Runs queued work until there is none left or the time budget (milliseconds) is spent, and counts the time.
// 0x000000014131DF70
void Service_14131DF70::Run(unsigned int nBudget)
{
    Guard_14131DF70 tGuard(reinterpret_cast<Lock_14131DF70*>(aLock));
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
