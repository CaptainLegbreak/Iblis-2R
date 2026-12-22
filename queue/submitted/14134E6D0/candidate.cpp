extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

typedef unsigned int uint32_t;

struct D2FileTimeStrc
{
    uint32_t dwLowDateTime;                 // 0x00
    uint32_t dwHighDateTime;                // 0x04
};

typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pFileTime);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620

union LargeTime_14134E6D0
{
    struct
    {
        uint32_t nLow;
        uint32_t nHigh;
    };
    long long nQuad;
};

struct Stats_141320D30
{
    double dAverage;                        // 0x00
    double dMin;                            // 0x08
    double dMax;                            // 0x10
    double dTotal;                          // 0x18
};
void sub_0000000141320D30(const int* pValue, Stats_141320D30* pStats, int nMode);   // 0x0000000141320D30

struct Modules_14138DD20
{
    void CheckFlush();   // 0x000000014138DD20
};

// Unix seconds of a file time.
inline int ToSeconds_14134E6D0(const D2FileTimeStrc& tFileTime)
{
    LargeTime_14134E6D0 tTime;
    tTime.nHigh = tFileTime.dwHighDateTime;
    tTime.nLow = tFileTime.dwLowDateTime;
    return (int)((tTime.nQuad * 100 - (long long)(116444736000000000ull * 100)) / 1000000000);
}

// Unix seconds now.
inline int NowSeconds_14134E6D0()
{
    D2FileTimeStrc tFileTime;
    g_0000000141D1CA40(&tFileTime);
    return ToSeconds_14134E6D0(tFileTime);
}

struct State_14134E6D0
{
    char unk0x000[0xA8];
    unsigned int nFlags;                    // 0xA8
    int nStartTime;                         // 0xAC
    int nIndex;                             // 0xB0
    char unk0xB4[4];
    Stats_141320D30 tStats;                 // 0xB8
    char unk0xD8[0x120 - 0xD8];
    int nMode;                              // 0x120
    char unk0x124[0x17C - 0x124];
    int nValue;                             // 0x17C
    long long nMicroseconds;                // 0x180
};

struct Handle_14134E6D0
{
    State_14134E6D0* pState;

    void CheckThread()
    {
        if (pState && (bool)((pState->nFlags >> 4) & 1) && g_0000000141EBD620)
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
        pState->nStartTime = NowSeconds_14134E6D0();
        sub_0000000141320D30(&pState->nValue, &pState->tStats, pState->nMode);
    }
};

struct Inner_14134E6D0
{
    char unk0x00[0x30];
    Modules_14138DD20* pModules;            // 0x30
    char unk0x38[0x58 - 0x38];
    Handle_14134E6D0 tStarted;              // 0x58
    char unk0x60[8];
    Handle_14134E6D0 tElapsed;              // 0x68
};

struct Owner_14134E6D0
{
    void* pVtbl;                            // 0x00
    Inner_14134E6D0* pInner;                // 0x08

    bool Update();
};

// 0x000000014134E6D0
bool Owner_14134E6D0::Update()
{
    pInner->pModules->CheckFlush();
    D2FileTimeStrc tFileTime;
    g_0000000141D1CA40(&tFileTime);
    int nNow = ToSeconds_14134E6D0(tFileTime);
    int nStarted = pInner->tStarted.GetSeconds();
    pInner->tElapsed.Set(nNow - nStarted);
    return true;
}
