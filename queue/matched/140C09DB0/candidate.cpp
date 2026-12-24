// 0x0000000140C09DB0  writes the milliseconds since the given start time (nanoseconds from the performance
// counter) into a submessage reached through the context's +0x5085F8 object

typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860; // 0x0000000141C2D860
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);

struct sub_0000000140C09DB0_Message
{
    char _unk0x00[0x10];
    unsigned int nHasBits;                           // +0x10
    char _unk0x14[0xC];
    __int64 nElapsedMs;                              // +0x20
    __int64 nUnknown28;                              // +0x28
};

char* sub_0000000140B8B7B0();                                       // 0x0000000140B8B7B0
// iblis: differs this unit's own view of the types; same registers and sizes
struct Manager_C84210;
Manager_C84210* sub_0000000140C088E0();                                       // 0x0000000140C088E0
sub_0000000140C09DB0_Message* sub_00000001400640D0(void* pOwner);   // 0x00000001400640D0
// iblis: differs this unit's own view of the types; same registers and sizes

struct sub_0000000140C09DB0_Time
{
    unsigned __int64 nNanoseconds;
    sub_0000000140C09DB0_Time(unsigned __int64 n) : nNanoseconds(n) {}
};

struct Start_140C09DB0
{
    char _unk0x00[0x58];
    sub_0000000140C09DB0_Time tStart;                // +0x58
    bool bStarted;                                   // +0x60
};

inline sub_0000000140C09DB0_Time sub_0000000140C09DB0_Now()
{
    __int64 counter;
    QueryPerformanceCounter(&counter);
    unsigned __int64 nCount = counter;
    unsigned __int64 nFrequency = g_0000000141C2D860();
    unsigned __int64 nWhole = nCount / nFrequency;
    unsigned __int64 nPart = nCount % nFrequency;
    return sub_0000000140C09DB0_Time(nWhole * 1000000000 + nPart * 1000000000 / nFrequency);
}

// 0x0000000140C09DB0
void sub_0000000140C09DB0(Start_140C09DB0* pStart)
{
    sub_0000000140C09DB0_Message* pMessage = sub_00000001400640D0(reinterpret_cast<char*>(sub_0000000140C088E0()) + 0x3038);
    sub_0000000140C09DB0_Time now = sub_0000000140C09DB0_Now();
    auto& tNanoseconds = now.nNanoseconds;
    __int64 nElapsedMs = 0;
    if (pStart->bStarted)
        nElapsedMs = (__int64)(tNanoseconds - pStart->tStart.nNanoseconds) / 1000000;
    __int64 nUnknown28 = *reinterpret_cast<__int64*>(sub_0000000140B8B7B0() + 0x5085F8);
    pMessage->nHasBits |= 6;
    pMessage->nElapsedMs = nElapsedMs;
    pMessage->nUnknown28 = nUnknown28;
}
