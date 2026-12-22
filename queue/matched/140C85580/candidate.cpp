// iblis: std:c++17
#include <optional>
typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38; // 0x0000000141D1CA38
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);

struct Registry_140C062C0;
struct Manager_C84210;
struct Owner;
struct Entry;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
Manager_C84210* sub_0000000140C84210();   // 0x0000000140C84210
Entry* sub_0000000140069570(Owner* self);   // 0x0000000140069570

// The frame statistics record filled here (fields as this function uses them).
struct StatsRecord_140C85580
{
    char aPad00[0x10];
    unsigned int nFlags;            // 0x10
    char aPad14[0xC];
    long long nLoadMs;              // 0x20
    long long nSinceLastMs;         // 0x28
    unsigned long long nCount;      // 0x30
    int nMode;                      // 0x38

    void set_count(unsigned long long n) { nFlags |= 0x10; nCount = n; }
    void set_since_last(long long n) { nFlags |= 4; nSinceLastMs = n; }
};

// Load timing state inside the registry singleton.
struct Clock_140C85580
{
    char aPad[0x508758];
    int nMode;                      // 0x508758
    unsigned int nCount;            // 0x50875C
    char aPad508760[8];
    long long nStartNs;             // 0x508768
    long long nEndNs;               // 0x508770
};

struct Self_140C85580
{
    char aPad[0x48];
    std::optional<long long> tLastNs;   // 0x48
};

inline unsigned long long NowNs()
{
    __int64 counter;
    QueryPerformanceCounter(&counter);
    unsigned __int64 ticks = counter;
    unsigned __int64 frequency = g_0000000141D1CA38();
    return (ticks / frequency) * 1000000000 + (ticks % frequency) * 1000000000 / frequency;
}

inline Clock_140C85580* GetClock()
{
    return (Clock_140C85580*)sub_0000000140C062C0();
}

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_140C85580(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// Records the load statistics and the time since the previous call.
// 0x0000000140C85580
void sub_0000000140C85580(Self_140C85580* self)
{
    DroppedBuffer_140C85580(3);
    StatsRecord_140C85580* pRecord = (StatsRecord_140C85580*)sub_0000000140069570((Owner*)((char*)sub_0000000140C84210() + 0x32A8));
    struct W_nNow_1 { unsigned long long v; }; W_nNow_1 w_nNow; w_nNow.v = NowNs();
    Clock_140C85580* pClock = GetClock();
    pRecord->nLoadMs = (pClock->nEndNs - pClock->nStartNs) / 1000000;
    pRecord->nFlags |= 2;
    switch (GetClock()->nMode)
    {
    case 0: pRecord->nMode = 0; break;
    case 1: pRecord->nMode = 1; break;
    case 2: pRecord->nMode = 2; break;
    case 3: pRecord->nMode = 3; break;
    case 4: pRecord->nMode = 4; break;
    default: goto skip;
    }
    pRecord->nFlags |= 8;
skip:
    if (GetClock()->nCount)
        pRecord->set_count(GetClock()->nCount);
    if (self->tLastNs)
        pRecord->set_since_last((long long)(w_nNow.v - *self->tLastNs) / 1000000);
    self->tLastNs = w_nNow.v;
}
