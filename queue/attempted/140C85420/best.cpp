typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38; // 0x0000000141D1CA38
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);

struct Registry_140C062C0;
struct Manager_C84210;
struct Owner;
struct Entry;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
Manager_C84210* sub_0000000140C84210();   // 0x0000000140C84210
Entry* sub_00000001400696D0(Owner* self);   // 0x00000001400696D0

// Frame timing record filled for the profiler (fields as this function uses them).
struct TimingRecord_140C85420
{
    char aPad00[0x10];
    unsigned int nFlags;            // 0x10
    char aPad14[0xC];
    long long nFrameMs;             // 0x20
    long long nSinceLastMs;         // 0x28
    long long nFrameId;             // 0x30

    void SetFrame(long long nId, long long nMs)
    {
        nFlags |= 0xA;
        nFrameId = nId;
        nFrameMs = nMs;
    }
};

// Clock state inside the registry singleton.
struct Clock_140C85420
{
    char aPad[0x5085D0];
    long long nStartNs;             // 0x5085D0
    char aPad5085D8[0x18];
    int nRunning;                   // 0x5085F0
    char aPad5085F4[4];
    long long nFrameId;             // 0x5085F8
    char aPad508600[0xC0];
    long long nStopNs;              // 0x5086C0
};

struct Self_140C85420
{
    char aPad[0x58];
    long long nLastNs;              // 0x58
    char bHasLast;                  // 0x60
};

inline unsigned long long NowNs()
{
    __int64 counter;
    QueryPerformanceCounter(&counter);
    unsigned __int64 ticks = counter;
    unsigned __int64 frequency = g_0000000141D1CA38();
    return (ticks / frequency) * 1000000000 + (ticks % frequency) * 1000000000 / frequency;
}

inline Clock_140C85420* GetClock()
{
    return (Clock_140C85420*)sub_0000000140C062C0();
}

inline long long ElapsedNs()
{
    Clock_140C85420* pClock = GetClock();
    long long nElapsed;
    if (pClock->nRunning == 1)
        nElapsed = NowNs() - pClock->nStartNs;
    else
        nElapsed = pClock->nStopNs - pClock->nStartNs;
    return nElapsed / 1000000;
}

// Records the frame's duration and the time since the previous call.
// 0x0000000140C85420
void sub_0000000140C85420(Self_140C85420* self)
{
    TimingRecord_140C85420* pRecord = (TimingRecord_140C85420*)sub_00000001400696D0((Owner*)((char*)sub_0000000140C84210() + 0x2D78));
    long long nNow = NowNs();
    pRecord->SetFrame(GetClock()->nFrameId, ElapsedNs());
    if (self->bHasLast)
    {
        pRecord->nSinceLastMs = (nNow - self->nLastNs) / 1000000;
        pRecord->nFlags |= 4;
    }
    self->nLastNs = nNow;
    if (!self->bHasLast)
        self->bHasLast = true;
}
