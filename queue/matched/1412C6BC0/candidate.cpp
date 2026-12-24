extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

typedef unsigned int uint32_t;

struct D2FileTimeStrc
{
    uint32_t dwLowDateTime;                 // 0x00
    uint32_t dwHighDateTime;                // 0x04
};

typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pFileTime);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268

union LargeTime_1412C6BC0
{
    struct
    {
        uint32_t nLow;
        uint32_t nHigh;
    };
    long long nQuad;
};

struct Stats_14129A780
{
    double dAverage;                        // 0x00
    double dMin;                            // 0x08
    double dMax;                            // 0x10
    double dTotal;                          // 0x18
};
void sub_000000014129A780(const int* pValue, Stats_14129A780* pStats, int nMode);   // 0x000000014129A780

struct Modules_1412FEE20
{
    void CheckFlush();   // 0x00000001412FEE20
};

// Unix seconds of a file time.
inline int ToSeconds_1412C6BC0(const D2FileTimeStrc& tFileTime)
{
    LargeTime_1412C6BC0 tTime;
    tTime.nHigh = tFileTime.dwHighDateTime;
    tTime.nLow = tFileTime.dwLowDateTime;
    return (int)((tTime.nQuad * 100 - (long long)(116444736000000000ull * 100)) / 1000000000);
}

// Unix seconds now.
inline int NowSeconds_1412C6BC0()
{
    D2FileTimeStrc tFileTime;
    g_0000000141C2D868(&tFileTime);
    return ToSeconds_1412C6BC0(tFileTime);
}

struct State_1412C6BC0
{
    char unk0x000[0xA8];
    unsigned int nFlags;                    // 0xA8
    int nStartTime;                         // 0xAC
    int nIndex;                             // 0xB0
    char unk0xB4[4];
    Stats_14129A780 tStats;                 // 0xB8
    char unk0xD8[0x120 - 0xD8];
    int nMode;                              // 0x120
    char unk0x124[0x17C - 0x124];
    int nValue;                             // 0x17C
    long long nMicroseconds;                // 0x180
};

struct Handle_1412C6BC0
{
    State_1412C6BC0* pState;

    void CheckThread()
    {
        if (pState && (bool)((pState->nFlags >> 4) & 1) && g_0000000141DCE268)
            GetCurrentThreadId();
    }
    int GetSeconds()
    {
        CheckThread();
        unsigned long long nSeconds = pState->nMicroseconds / 1000000;
        return (int)(nSeconds <= 0x7FFFFFFF ? nSeconds : 0x7FFFFFFF);
    }
    void Set(const int& nValue)
    {
        CheckThread();
        pState->nValue = nValue;
        pState->nIndex = -1;
        pState->nStartTime = NowSeconds_1412C6BC0();
        sub_000000014129A780(&pState->nValue, &pState->tStats, pState->nMode);
    }
};

struct Inner_1412C6BC0
{
    char unk0x00[0x30];
    Modules_1412FEE20* pModules;            // 0x30
    char unk0x38[0x58 - 0x38];
    Handle_1412C6BC0 tStarted;              // 0x58
    char unk0x60[8];
    Handle_1412C6BC0 tElapsed;              // 0x68
};

struct Owner_1412C6BC0
{
    void* pVtbl;                            // 0x00
    Inner_1412C6BC0* pInner;                // 0x08

    bool Update();
};

// 0x00000001412C6BC0
bool Owner_1412C6BC0::Update()
{
    pInner->pModules->CheckFlush();
    D2FileTimeStrc tFileTime;
    g_0000000141C2D868(&tFileTime);
    int nNow = ToSeconds_1412C6BC0(tFileTime);
    int nStarted = pInner->tStarted.GetSeconds();
    pInner->tElapsed.Set(nNow - nStarted);
    return true;
}
