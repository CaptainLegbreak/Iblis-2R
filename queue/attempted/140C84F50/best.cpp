// iblis: std:c++17
typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38; // 0x0000000141D1CA38
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);

struct Manager_C84210;
Manager_C84210* sub_0000000140C84210();   // 0x0000000140C84210

struct Message_1407293E0;
struct Child_1407293E0;
Child_1407293E0* sub_00000001407293E0(Message_1407293E0* pThis);   // 0x00000001407293E0
Message_1407293E0* sub_0000000140085A90(void* pEntry);             // 0x0000000140085A90

struct Duration_140C84F50
{
    char pad0[0x10];
    unsigned int nHasBits;          // 0x10
    char pad14[4];
    long long nMilliseconds;        // 0x18
};

struct Timer_140C84F50
{
    char pad0[8];
    long long nStart;               // 0x08, in nanoseconds
};

inline long long Now_140C84F50()
{
    __int64 counter;
    QueryPerformanceCounter(&counter);
    unsigned __int64 ticks = counter;
    unsigned __int64 frequency = g_0000000141D1CA38();
    unsigned __int64 nWhole = ticks / frequency;
    unsigned __int64 nPart = ticks % frequency * 1000000000 / frequency;
    return nPart + nWhole * 1000000000;
}

// Records the milliseconds elapsed since the timer started into the manager's duration field.
// 0x0000000140C84F50
void sub_0000000140C84F50(Timer_140C84F50* pTimer)
{
    long long nElapsed = (Now_140C84F50() - pTimer->nStart) / 1000000;
    Duration_140C84F50* pDuration = reinterpret_cast<Duration_140C84F50*>(
        sub_00000001407293E0(sub_0000000140085A90(reinterpret_cast<char*>(sub_0000000140C84210()) + 0xBA8)));
    pDuration->nHasBits |= 1;
    pDuration->nMilliseconds = nElapsed;
}
