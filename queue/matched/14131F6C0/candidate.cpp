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

union LargeTime_14131F6C0
{
    struct
    {
        uint32_t nLow;
        uint32_t nHigh;
    };
    long long nQuad;
};

struct Stats_141320860
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
    void* pAllocator;
};

void sub_0000000141320860(const unsigned int* pSample, Stats_141320860* pStats, int nMode);   // 0x0000000141320860

struct State_14131F6C0
{
    char unk0x000[0xA8];
    unsigned int nFlags;                    // 0xA8
    int nStartTime;                         // 0xAC
    int nIndex;                             // 0xB0
    char unk0xB4[4];
    Stats_141320860 tList;        // 0xB8
    char unk0xD8[0x120 - 0xD8];
    int nCount;                             // 0x120
    char unk0x124[0x17C - 0x124];
    int nGeneration;                        // 0x17C
};

struct Handle_14131F6C0
{
    State_14131F6C0* pState;

    int* Advance(const int* pStep);
};

// Like Restart (0x14131F280) for an int generation, but moves the generation on by a given step.
// 0x000000014131F6C0
int* Handle_14131F6C0::Advance(const int* pStep)
{
    if (pState && (bool)((pState->nFlags >> 4) & 1) && g_0000000141EBD620)
        GetCurrentThreadId();
    pState->nGeneration += *pStep;
    pState->nIndex = -1;
    D2FileTimeStrc tFileTime;
    g_0000000141D1CA40(&tFileTime);
    LargeTime_14131F6C0 tTime;
    tTime.nHigh = tFileTime.dwHighDateTime;
    tTime.nLow = tFileTime.dwLowDateTime;
    // File time is in 100 ns steps from 1601; the epoch offset times 100 wraps in 64 bits, as the original computes it.
    pState->nStartTime = (int)((tTime.nQuad * 100 - (long long)(116444736000000000ull * 100)) / 1000000000);
    sub_0000000141320860((const unsigned int*)&pState->nGeneration, &pState->tList, pState->nCount);
    return &pState->nGeneration;
}
