// 0x0000000140C85110  writes the milliseconds since the last call (nanoseconds from the performance
// counter) into a submessage reached through the context's +0xF90 object

typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38; // 0x0000000141D1CA38
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);

struct sub_0000000140C85110_Message
{
    char _unk0x00[0x10];
    unsigned int nHasBits;                           // +0x10
    char _unk0x14[0x14];
    __int64 nElapsedMs;                              // +0x28
};

char* sub_0000000140C84210();                                       // 0x0000000140C84210
// iblis: differs this unit's own view of the types; same registers and sizes
void* sub_0000000140085920(void* pObject);                          // 0x0000000140085920
// iblis: differs this unit's own view of the types; same registers and sizes
sub_0000000140C85110_Message* sub_00000001400787B0(void* pOwner);   // 0x00000001400787B0
// iblis: differs this unit's own view of the types; same registers and sizes

struct sub_0000000140C85110_Time
{
    unsigned __int64 nNanoseconds;
    sub_0000000140C85110_Time(unsigned __int64 n) : nNanoseconds(n) {}
};

struct Start_140C85110
{
    char pad00[0x28];
    sub_0000000140C85110_Time tStart;                 // +0x28
};

inline sub_0000000140C85110_Time sub_0000000140C85110_Now()
{
    __int64 counter;
    QueryPerformanceCounter(&counter);
    unsigned __int64 nCount = counter;
    unsigned __int64 nFrequency = g_0000000141D1CA38();
    unsigned __int64 nWhole = nCount / nFrequency;
    unsigned __int64 nPart = nCount % nFrequency;
    return sub_0000000140C85110_Time(nWhole * 1000000000 + nPart * 1000000000 / nFrequency);
}

inline sub_0000000140C85110_Time operator-(const sub_0000000140C85110_Time& a, const sub_0000000140C85110_Time& b) { return sub_0000000140C85110_Time(a.nNanoseconds - b.nNanoseconds); }
inline sub_0000000140C85110_Time ToMs(const sub_0000000140C85110_Time& t) { return sub_0000000140C85110_Time((__int64)t.nNanoseconds / 1000000); }

// 0x0000000140C85110
void sub_0000000140C85110(Start_140C85110* pStart)
{
    sub_0000000140C85110_Time now = sub_0000000140C85110_Now();
    sub_0000000140C85110_Time tMs = ToMs(now - pStart->tStart);
    sub_0000000140C85110_Message* pMessage = sub_00000001400787B0(sub_0000000140085920(sub_0000000140C84210() + 0xF90));
    pMessage->nHasBits |= 0x10;
    pMessage->nElapsedMs = tMs.nNanoseconds;
    pStart->tStart = now;
}
