// Source by chat 2r-cl08 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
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

union LargeTime_141298CD0
{
    struct
    {
        uint32_t nLow;
        uint32_t nHigh;
    };
    long long nQuad;
};

struct Stats_141299930
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
    void* pAllocator;
};

void sub_0000000141299930(const unsigned long long* pSample, Stats_141299930* pStats, int nMode);   // 0x0000000141299930

struct State_141298CD0
{
    char unk0x000[0xA8];
    unsigned int nFlags;                    // 0xA8
    int nStartTime;                         // 0xAC
    int nIndex;                             // 0xB0
    char unk0xB4[4];
    Stats_141299930 tList;        // 0xB8
    char unk0xD8[0x120 - 0xD8];
    int nCount;                             // 0x120
    char unk0x124[0x180 - 0x124];
    unsigned long long nGeneration;         // 0x180
};

struct Handle_141298CD0
{
    State_141298CD0* pState;

    unsigned long long* Restart();
};

// Starts the state over: a new generation, no index, the start time in Unix seconds, then resets the matching data.
// 0x0000000141298CD0
unsigned long long* Handle_141298CD0::Restart()
{
    if (pState && (bool)((pState->nFlags >> 4) & 1) && g_0000000141DCE268)
        GetCurrentThreadId();
    ++pState->nGeneration;
    pState->nIndex = -1;
    D2FileTimeStrc tFileTime;
    g_0000000141C2D868(&tFileTime);
    LargeTime_141298CD0 tTime;
    tTime.nHigh = tFileTime.dwHighDateTime;
    tTime.nLow = tFileTime.dwLowDateTime;
    // File time is in 100 ns steps from 1601; the epoch offset times 100 wraps in 64 bits, as the original computes it.
    pState->nStartTime = (int)((tTime.nQuad * 100 - (long long)(116444736000000000ull * 100)) / 1000000000);
    sub_0000000141299930((const unsigned long long*)&pState->nGeneration, &pState->tList, pState->nCount);
    return &pState->nGeneration;
}
