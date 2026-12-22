typedef unsigned int uint32_t;

struct D2FileTimeStrc
{
    uint32_t dwLowDateTime;                 // 0x00
    uint32_t dwHighDateTime;                // 0x04
};

typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pFileTime);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40

union LargeTime_14130CFA0
{
    struct
    {
        uint32_t nLow;
        uint32_t nHigh;
    };
    long long nQuad;
};

// Unix time now in microseconds.
inline long long NowMicroseconds_14130CFA0()
{
    D2FileTimeStrc tFileTime;
    g_0000000141D1CA40(&tFileTime);
    LargeTime_14130CFA0 tTime;
    tTime.nHigh = tFileTime.dwHighDateTime;
    tTime.nLow = tFileTime.dwLowDateTime;
    return (tTime.nQuad * 100 - (long long)(116444736000000000ull * 100)) / 1000;
}

struct State_14131F280;
struct Handle_14131F280
{
    State_14131F280* pState;

    unsigned long long* Restart();   // 0x000000014131F280
};
struct State_14131F6C0;
struct Handle_14131F6C0
{
    State_14131F6C0* pState;

    int* Advance(const int* pStep);   // 0x000000014131F6C0
};

class Lock_14130CFA0
{
public:
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

class Source_14130CFA0
{
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual bool Pump();   // +0x28
};

class Callable_14130CFA0
{
public:
    virtual void Slot0();
    virtual void Call();
};

// Tagged pointer: bit 0 set means the callable is on the heap.
struct Function_14130CFA0
{
    unsigned long long nValue;

    Callable_14130CFA0* GetObject()
    {
        return (*(const unsigned char*)this & 1) ? (Callable_14130CFA0*)(nValue & ~1ull) : (Callable_14130CFA0*)this;
    }
    void operator()()
    {
        if (GetObject())
            GetObject()->Call();
    }
};

struct Guard_14130CFA0
{
    Lock_14130CFA0* pLock;
    Guard_14130CFA0(Lock_14130CFA0* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_14130CFA0() { pLock->Unlock(); }
};

struct Pump_14130CFA0
{
    void* pVtbl;                            // 0x000
    Lock_14130CFA0 tLock;                   // 0x008
    char pad010[0xF0 - 0x10];
    Source_14130CFA0* pSource;              // 0x0F0
    char pad0F8[0x168 - 0xF8];
    bool bPumping;                          // 0x168
    char pad169[7];
    Handle_14131F280 tPumps;                // 0x170
    char pad178[8];
    Handle_14131F280 tSlices;               // 0x180
    char pad188[8];
    Handle_14131F6C0 tTime;                 // 0x190
    char pad198[8];
    Function_14130CFA0 tDone;               // 0x1A0

    void Run(unsigned int nMilliseconds);
};

// 0x000000014130CFA0
void Pump_14130CFA0::Run(unsigned int nMilliseconds)
{
    Guard_14130CFA0 tGuard(&tLock);
    tPumps.Restart();
    bPumping = true;
    long long nNow = NowMicroseconds_14130CFA0();
    long long nStart = nNow;
    long long nEnd = nNow + nMilliseconds * 1000ll;
    while (pSource->Pump() && nNow < nEnd)
    {
        tSlices.Restart();
        nNow = NowMicroseconds_14130CFA0();
    }
    { const int& nElapsed = (int)((nNow - nStart) / 1000); tTime.Advance(&nElapsed); }
    bPumping = false;
    tDone();
}
