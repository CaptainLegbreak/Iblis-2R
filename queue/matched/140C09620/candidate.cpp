// 0x0000000140C09620  writes the milliseconds since the given start time (nanoseconds from the performance
// counter) into a submessage reached through the context's +0xBA8 object

typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860; // 0x0000000141C2D860
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);

struct sub_0000000140C09620_Message
{
    char _unk0x00[0x10];
    unsigned int nHasBits;                           // +0x10
    char _unk0x14[0x4];
    __int64 nElapsedMs;                              // +0x18
};

char* sub_0000000140C088E0();                                       // 0x0000000140C088E0
// iblis: differs this unit's own view of the types; same registers and sizes
void* sub_0000000140076D80(void* pObject);                          // 0x0000000140076D80
// iblis: differs this unit's own view of the types; same registers and sizes
sub_0000000140C09620_Message* sub_00000001406B96E0(void* pOwner);   // 0x00000001406B96E0
// iblis: differs this unit's own view of the types; same registers and sizes

struct sub_0000000140C09620_Time
{
    unsigned __int64 nNanoseconds;
    sub_0000000140C09620_Time(unsigned __int64 n) : nNanoseconds(n) {}
};

struct Start_140C09620
{
    void* p00;                                       // +0x00
    sub_0000000140C09620_Time tStart;                // +0x08
};

inline sub_0000000140C09620_Time sub_0000000140C09620_Now()
{
    __int64 counter;
    QueryPerformanceCounter(&counter);
    unsigned __int64 nCount = counter;
    unsigned __int64 nFrequency = g_0000000141C2D860();
    unsigned __int64 nWhole = nCount / nFrequency;
    unsigned __int64 nPart = nCount % nFrequency;
    return sub_0000000140C09620_Time(nWhole * 1000000000 + nPart * 1000000000 / nFrequency);
}

// 0x0000000140C09620
void sub_0000000140C09620(Start_140C09620* pStart)
{
    sub_0000000140C09620_Time now = sub_0000000140C09620_Now();
    auto& tNanoseconds = now.nNanoseconds;
    __int64 nElapsedMs = (__int64)(tNanoseconds - pStart->tStart.nNanoseconds) / 1000000;
    sub_0000000140C09620_Message* pMessage = sub_00000001406B96E0(sub_0000000140076D80(sub_0000000140C088E0() + 0xBA8));
    pMessage->nHasBits |= 1;
    pMessage->nElapsedMs = nElapsedMs;
}
