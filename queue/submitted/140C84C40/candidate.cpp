// 0x0000000140C84C40  writes the milliseconds since the given start time (nanoseconds from the performance
// counter) into a submessage reached through the context's +0x270 object

typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38; // 0x0000000141D1CA38
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);

struct sub_0000000140C84C40_Message
{
    char _unk0x00[0x10];
    unsigned int nHasBits;                           // +0x10
    char _unk0x14[0xC];
    __int64 nElapsedMs;                              // +0x20
};

char* sub_0000000140C84210();                                       // 0x0000000140C84210
// iblis: differs this unit's own view of the types; same registers and sizes
void* sub_0000000140069A60(void* pObject);                          // 0x0000000140069A60
// iblis: differs this unit's own view of the types; same registers and sizes
sub_0000000140C84C40_Message* sub_00000001407133C0(void* pOwner);   // 0x00000001407133C0
// iblis: differs this unit's own view of the types; same registers and sizes

struct sub_0000000140C84C40_Time
{
    unsigned __int64 nNanoseconds;
    sub_0000000140C84C40_Time(unsigned __int64 n) : nNanoseconds(n) {}
};

inline sub_0000000140C84C40_Time sub_0000000140C84C40_Now()
{
    __int64 counter;
    QueryPerformanceCounter(&counter);
    unsigned __int64 nCount = counter;
    unsigned __int64 nFrequency = g_0000000141D1CA38();
    unsigned __int64 nWhole = nCount / nFrequency;
    unsigned __int64 nPart = nCount % nFrequency;
    return sub_0000000140C84C40_Time(nWhole * 1000000000 + nPart * 1000000000 / nFrequency);
}

// 0x0000000140C84C40
void sub_0000000140C84C40(sub_0000000140C84C40_Time* pStart)
{
    sub_0000000140C84C40_Time now = sub_0000000140C84C40_Now();
    auto& vRef = now.nNanoseconds;
    __int64 nElapsedMs = (__int64)(vRef - pStart->nNanoseconds) / 1000000;
    sub_0000000140C84C40_Message* pMessage = sub_00000001407133C0(sub_0000000140069A60(sub_0000000140C84210() + 0x270));
    pMessage->nHasBits |= 2;
    pMessage->nElapsedMs = nElapsedMs;
}
