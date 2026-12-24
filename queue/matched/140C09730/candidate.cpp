// 0x0000000140C09730  writes the milliseconds since the last call (nanoseconds from the performance
// counter) into a submessage reached through the context's +0xEE8 object

typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860; // 0x0000000141C2D860
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);

struct sub_0000000140C09730_Message
{
    char _unk0x00[0x10];
    unsigned int nHasBits;                           // +0x10
    char _unk0x14[0x1C];
    __int64 nElapsedMs;                              // +0x30
};

char* sub_0000000140C088E0();                                       // 0x0000000140C088E0
// iblis: differs this unit's own view of the types; same registers and sizes
void* sub_0000000140C0E710(void* pObject);                          // 0x0000000140C0E710
// iblis: differs this unit's own view of the types; same registers and sizes
sub_0000000140C09730_Message* sub_0000000140C06CA0(void* pOwner);   // 0x0000000140C06CA0
// iblis: differs this unit's own view of the types; same registers and sizes

struct sub_0000000140C09730_Time
{
    unsigned __int64 nNanoseconds;
    sub_0000000140C09730_Time(unsigned __int64 n) : nNanoseconds(n) {}
};

struct Start_140C09730
{
    char pad00[0x30];
    sub_0000000140C09730_Time tStart;                 // +0x30
};

inline sub_0000000140C09730_Time sub_0000000140C09730_Now()
{
    __int64 counter;
    QueryPerformanceCounter(&counter);
    unsigned __int64 nCount = counter;
    unsigned __int64 nFrequency = g_0000000141C2D860();
    unsigned __int64 nWhole = nCount / nFrequency;
    unsigned __int64 nPart = nCount % nFrequency;
    return sub_0000000140C09730_Time(nWhole * 1000000000 + nPart * 1000000000 / nFrequency);
}

inline sub_0000000140C09730_Time operator-(const sub_0000000140C09730_Time& a, const sub_0000000140C09730_Time& b) { return sub_0000000140C09730_Time(a.nNanoseconds - b.nNanoseconds); }
inline sub_0000000140C09730_Time ToMs(const sub_0000000140C09730_Time& t) { return sub_0000000140C09730_Time((__int64)t.nNanoseconds / 1000000); }

// 0x0000000140C09730
void sub_0000000140C09730(Start_140C09730* pStart)
{
    sub_0000000140C09730_Time now = sub_0000000140C09730_Now();
    sub_0000000140C09730_Time tMs = ToMs(now - pStart->tStart);
    sub_0000000140C09730_Message* pMessage = sub_0000000140C06CA0(sub_0000000140C0E710(sub_0000000140C088E0() + 0xEE8));
    pMessage->nHasBits |= 8;
    pMessage->nElapsedMs = tMs.nNanoseconds;
    pStart->tStart = now;
}
