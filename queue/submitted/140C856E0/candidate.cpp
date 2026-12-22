// 0x0000000140C856E0  writes the milliseconds since the given start time (nanoseconds from the performance
// counter) into a submessage reached through the context's +0x5085F8 object

typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38; // 0x0000000141D1CA38
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);

struct sub_0000000140C856E0_Message
{
    char _unk0x00[0x10];
    unsigned int nHasBits;                           // +0x10
    char _unk0x14[0xC];
    __int64 nElapsedMs;                              // +0x20
    __int64 nUnknown28;                              // +0x28
};

char* sub_0000000140C062C0();                                       // 0x0000000140C062C0
// iblis: differs this unit's own view of the types; same registers and sizes
struct Manager_C84210;
Manager_C84210* sub_0000000140C84210();                                       // 0x0000000140C84210
sub_0000000140C856E0_Message* sub_0000000140069620(void* pOwner);   // 0x0000000140069620
// iblis: differs this unit's own view of the types; same registers and sizes

struct sub_0000000140C856E0_Time
{
    unsigned __int64 nNanoseconds;
    sub_0000000140C856E0_Time(unsigned __int64 n) : nNanoseconds(n) {}
};

struct Start_140C856E0
{
    char _unk0x00[0x58];
    sub_0000000140C856E0_Time tStart;                // +0x58
    bool bStarted;                                   // +0x60
};

inline sub_0000000140C856E0_Time sub_0000000140C856E0_Now()
{
    __int64 counter;
    QueryPerformanceCounter(&counter);
    unsigned __int64 nCount = counter;
    unsigned __int64 nFrequency = g_0000000141D1CA38();
    unsigned __int64 nWhole = nCount / nFrequency;
    unsigned __int64 nPart = nCount % nFrequency;
    return sub_0000000140C856E0_Time(nWhole * 1000000000 + nPart * 1000000000 / nFrequency);
}

// 0x0000000140C856E0
void sub_0000000140C856E0(Start_140C856E0* pStart)
{
    sub_0000000140C856E0_Message* pMessage = sub_0000000140069620(reinterpret_cast<char*>(sub_0000000140C84210()) + 0x3038);
    sub_0000000140C856E0_Time now = sub_0000000140C856E0_Now();
    auto& tNanoseconds = now.nNanoseconds;
    __int64 nElapsedMs = 0;
    if (pStart->bStarted)
        nElapsedMs = (__int64)(tNanoseconds - pStart->tStart.nNanoseconds) / 1000000;
    __int64 nUnknown28 = *reinterpret_cast<__int64*>(sub_0000000140C062C0() + 0x5085F8);
    pMessage->nHasBits |= 6;
    pMessage->nElapsedMs = nElapsedMs;
    pMessage->nUnknown28 = nUnknown28;
}
