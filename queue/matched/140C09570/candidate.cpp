// 0x0000000140C09570  writes the milliseconds since the last call (nanoseconds from the performance
// counter) into a submessage reached through the context's +0x9B0 object

typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860; // 0x0000000141C2D860
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);

struct sub_0000000140C09570_Message
{
    char _unk0x00[0x10];
    unsigned int nHasBits;                           // +0x10
    char _unk0x14[0x4];
    __int64 nElapsedMs;                              // +0x18
};

char* sub_0000000140C088E0();                                       // 0x0000000140C088E0
// iblis: differs this unit's own view of the types; same registers and sizes
void* sub_0000000140076E30(void* pObject);                          // 0x0000000140076E30
// iblis: differs this unit's own view of the types; same registers and sizes
sub_0000000140C09570_Message* sub_000000014006E7E0(void* pOwner);   // 0x000000014006E7E0
// iblis: differs this unit's own view of the types; same registers and sizes

struct sub_0000000140C09570_Time
{
    unsigned __int64 nNanoseconds;
    sub_0000000140C09570_Time(unsigned __int64 n) : nNanoseconds(n) {}
};

struct Start_140C09570
{
    char pad00[0x20];
    sub_0000000140C09570_Time tStart;                // +0x20
};

inline sub_0000000140C09570_Time sub_0000000140C09570_Now()
{
    __int64 counter;
    QueryPerformanceCounter(&counter);
    unsigned __int64 nCount = counter;
    unsigned __int64 nFrequency = g_0000000141C2D860();
    unsigned __int64 nWhole = nCount / nFrequency;
    unsigned __int64 nPart = nCount % nFrequency;
    return sub_0000000140C09570_Time(nWhole * 1000000000 + nPart * 1000000000 / nFrequency);
}

inline sub_0000000140C09570_Time operator-(const sub_0000000140C09570_Time& a, const sub_0000000140C09570_Time& b) { return sub_0000000140C09570_Time(a.nNanoseconds - b.nNanoseconds); }
inline sub_0000000140C09570_Time ToMs(const sub_0000000140C09570_Time& t) { return sub_0000000140C09570_Time((__int64)t.nNanoseconds / 1000000); }

// 0x0000000140C09570
void sub_0000000140C09570(Start_140C09570* pStart)
{
    sub_0000000140C09570_Time now = sub_0000000140C09570_Now();
    sub_0000000140C09570_Time tMs = ToMs(now - pStart->tStart);
    sub_0000000140C09570_Message* pMessage = sub_000000014006E7E0(sub_0000000140076E30(sub_0000000140C088E0() + 0x9B0));
    pMessage->nHasBits |= 1;
    pMessage->nElapsedMs = tMs.nNanoseconds;
    pStart->tStart = now;
}
