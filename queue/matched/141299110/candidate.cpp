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

union LargeTime_141299110
{
    struct
    {
        uint32_t nLow;
        uint32_t nHigh;
    };
    long long nQuad;
};

struct Stats_14129A2B0
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
    void* pAllocator;
};

void sub_000000014129A2B0(const unsigned int* pSample, Stats_14129A2B0* pStats, int nMode);   // 0x000000014129A2B0

struct State_141299110
{
    char unk0x000[0xA8];
    unsigned int nFlags;                    // 0xA8
    int nStartTime;                         // 0xAC
    int nIndex;                             // 0xB0
    char unk0xB4[4];
    Stats_14129A2B0 tList;        // 0xB8
    char unk0xD8[0x120 - 0xD8];
    int nCount;                             // 0x120
    char unk0x124[0x17C - 0x124];
    int nGeneration;                        // 0x17C
};

struct Handle_141299110
{
    State_141299110* pState;

    int* Advance(const int* pStep);
};

// Like Restart (0x141298CD0) for an int generation, but moves the generation on by a given step.
// 0x0000000141299110
int* Handle_141299110::Advance(const int* pStep)
{
    if (pState && (bool)((pState->nFlags >> 4) & 1) && g_0000000141DCE268)
        GetCurrentThreadId();
    pState->nGeneration += *pStep;
    pState->nIndex = -1;
    D2FileTimeStrc tFileTime;
    g_0000000141C2D868(&tFileTime);
    LargeTime_141299110 tTime;
    tTime.nHigh = tFileTime.dwHighDateTime;
    tTime.nLow = tFileTime.dwLowDateTime;
    // File time is in 100 ns steps from 1601; the epoch offset times 100 wraps in 64 bits, as the original computes it.
    pState->nStartTime = (int)((tTime.nQuad * 100 - (long long)(116444736000000000ull * 100)) / 1000000000);
    sub_000000014129A2B0((const unsigned int*)&pState->nGeneration, &pState->tList, pState->nCount);
    return &pState->nGeneration;
}
