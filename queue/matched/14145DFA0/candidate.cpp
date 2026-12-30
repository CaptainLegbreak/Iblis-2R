// iblis: std:c++17
struct CRITICAL_SECTION_14006DFD0;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_14006DFD0*);   // 0x000000014154E860
// iblis: differs the import by its Windows name, called with the section
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_14006DFD0*);   // 0x000000014154E858
// iblis: differs the import by its Windows name, called with the section
struct D2FileTimeStrc { unsigned int dwLowDateTime; unsigned int dwHighDateTime; };
union LargeTime_14146A1D0 { struct { unsigned int dwLow; unsigned int dwHigh; }; unsigned long long qwValue; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pFileTime);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868

struct Tree_140510DA0;
void sub_0000000140510DA0(Tree_140510DA0* pTree);   // 0x0000000140510DA0
void sub_00000001414514C0(void* pList, void* pHead);   // 0x00000001414514C0

struct Map_14145DFA0
{
    void* pRoot;                            // 0x00
    void* pFirst;                           // 0x08
    void* pLast;                            // 0x10
    unsigned char nColor;                   // 0x18
    unsigned long long nSize;               // 0x20

    __forceinline void clear()
    {
        sub_00000001414514C0(this, pRoot);
        pRoot = nullptr;
        pFirst = this;
        pLast = this;
        nSize = 0;
    }
};
struct Set_14145DFA0
{
    char a00[0x28];

    __forceinline void clear() { sub_0000000140510DA0(reinterpret_cast<Tree_140510DA0*>(this)); }
};
struct Time_14145DFA0
{
    long long nValue;                       // 0x00: nanoseconds
};
struct IClock_14145DFA0
{
    virtual void Slot0();
    virtual Time_14145DFA0* Now(Time_14145DFA0* pNow);
};
// What a session counted since its start.
struct Tracker_14145DFA0
{
    char a00[0x1F0];
    long long nStart;                       // 0x1F0
    long long nLast;                        // 0x1F8
    Map_14145DFA0 tCounts;                  // 0x200
    long long aTotals[16];                  // 0x228
    Set_14145DFA0 tSetA;                    // 0x2A8
    long long aA[5];                        // 0x2D0
    Set_14145DFA0 tSetB;                    // 0x2F8
    long long aB[5];                        // 0x320
    Set_14145DFA0 tSetC;                    // 0x348
    long long aC[5];                        // 0x370
    Set_14145DFA0 tSetD;                    // 0x398
    long long nD0;                          // 0x3C0
    long long nD1;                          // 0x3C8

    __forceinline void Reset(long long nNow)
    {
        nStart = nNow;
        nLast = 0;
        tCounts.clear();
        aTotals[0] = 0;
        aTotals[1] = 0;
        aTotals[2] = 0;
        aTotals[3] = 0;
        aTotals[4] = 0;
        aTotals[5] = 0;
        aTotals[6] = 0;
        aTotals[7] = 0;
        aTotals[8] = 0;
        aTotals[9] = 0;
        aTotals[10] = 0;
        aTotals[11] = 0;
        aTotals[12] = 0;
        aTotals[13] = 0;
        aTotals[14] = 0;
        aTotals[15] = 0;
        tSetA.clear();
        aA[0] = 0;
        aA[1] = 0;
        aA[2] = 0;
        aA[3] = 0;
        aA[4] = 0;
        tSetB.clear();
        aB[0] = 0;
        aB[1] = 0;
        aB[2] = 0;
        aB[3] = 0;
        aB[4] = 0;
        tSetC.clear();
        aC[0] = 0;
        aC[1] = 0;
        aC[2] = 0;
        aC[3] = 0;
        aC[4] = 0;
        tSetD.clear();
        nD0 = 0;
        nD1 = 0;
    }
};
struct Environment_14145DFA0
{
    char a00[0x218];
    IClock_14145DFA0* pClock;               // 0x218
};
__forceinline Time_14145DFA0* SystemNow_14145DFA0(Time_14145DFA0* pNow)
{
    D2FileTimeStrc tFileTime;
    g_0000000141C2D868(&tFileTime);
    LargeTime_14146A1D0 tTime;
    tTime.dwHigh = tFileTime.dwHighDateTime;
    tTime.dwLow = tFileTime.dwLowDateTime;
    const unsigned long long nNanoseconds = 100 * (tTime.qwValue - 116444736000000000ull);
    pNow->nValue = nNanoseconds;
    return pNow;
}
__forceinline long long Now_14145DFA0(const Environment_14145DFA0* p)
{
    Time_14145DFA0 t;
    if (IClock_14145DFA0* const pClock = p->pClock)
        pClock->Now(&t);
    else
        SystemNow_14145DFA0(&t);
    return t.nValue / 1000000;
}
struct Lock_14145DFA0
{
    CRITICAL_SECTION_14006DFD0* p;
    explicit Lock_14145DFA0(void* pSection)
    {
        EnterCriticalSection(static_cast<CRITICAL_SECTION_14006DFD0*>(pSection));
        p = static_cast<CRITICAL_SECTION_14006DFD0*>(pSection);
    }
    
    ~Lock_14145DFA0() { LeaveCriticalSection(p); }
};
struct Session_14145DFA0
{
    char a00[0x18];
    Environment_14145DFA0* pEnvironment;    // 0x18
    char a20[8];
    char aSection[0x28];                    // 0x28
    char a50[0x90];
    Tracker_14145DFA0* pTracker;            // 0xE0

    bool sub_000000014145DFA0();
};

// Starts the session's counts again from now.
// 0x000000014145DFA0
bool Session_14145DFA0::sub_000000014145DFA0()
{
    Lock_14145DFA0 tLock(aSection);
    const long long nNow = Now_14145DFA0(pEnvironment);
    pTracker->Reset(nNow);
    return true;
}
