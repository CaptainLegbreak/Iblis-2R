#include <intrin.h>
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
struct Slot_140C873D0{char unknown[0x30];int state;char tail[4];};
struct SlotArray_140C873D0{Slot_140C873D0* data;unsigned long long count;};
void sub_000000014006A7D0(SlotArray_140C873D0*,unsigned long long); // 0x000000014006A7D0
struct Owner_140069780{void* unknown;SlotArray_140C873D0 slots;char gap[0x240];unsigned long long next;void* lock;bool active;Slot_140C873D0* Current(){if(!slots.count)sub_000000014006A7D0(&slots,10);return slots.data+next;}};
Slot_140C873D0* sub_0000000140069780(Owner_140069780* self); // 0x0000000140069780

struct Manager_C84210;
Manager_C84210* sub_0000000140C84210();   // 0x0000000140C84210
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

// Inlined across files (LTCG); the verified body from 0x00000001400394C0.
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

// The fields of the registry's session state read here.
struct Session_140C85340
{
    char gap0[0x5081C8];
    unsigned int nValue;            // 0x5081C8
};

struct RegistryView_140C85340
{
    char gap0[0x508578];
    int nState;                     // 0x508578
    char gap57C[0x14];
    Session_140C85340* pSession;    // 0x508590
    char gap598[4];
    int nSubState;                  // 0x50859C
};

// The record taken from the manager's slot owner: a message with has-bits at +0x10.
struct Record_140C85340
{
    char gap0[0x10];
    unsigned int nHasBits;          // 0x10
    char gap14[0xC];
    long long nElapsedMs;           // 0x20
    unsigned long long nValue;      // 0x28
};

struct Timer_140C85340
{
    char gap0[0x38];
    unsigned long long nStartNs;    // 0x38
    bool bStarted;                  // 0x40
};

// Takes the manager's current record and fills in the milliseconds since the timer started (0 when it has not) and
// the session's value (0 unless the registry is in state 6 with a session and its sub-state is not 11).
// 0x0000000140C85340
void sub_0000000140C85340(Timer_140C85340* pTimer)
{
    Record_140C85340* pRecord = reinterpret_cast<Record_140C85340*>(sub_0000000140069780(
        reinterpret_cast<Owner_140069780*>(reinterpret_cast<char*>(sub_0000000140C84210()) + 0x2B08)));
    const unsigned long long nNow = TIME_GetNanoseconds();
    long long nElapsedMs = 0;
    if (pTimer->bStarted)
        nElapsedMs = (long long)(nNow - pTimer->nStartNs) / 1000000;
    unsigned int nValue = 0;
    RegistryView_140C85340* pRegistry = reinterpret_cast<RegistryView_140C85340*>(sub_0000000140C062C0());
    if (pRegistry->nState == 6 && pRegistry->pSession && pRegistry->nSubState != 11)
        nValue = pRegistry->pSession->nValue;
    pRecord->nHasBits |= 6;
    pRecord->nValue = nValue;
    pRecord->nElapsedMs = nElapsedMs;
}
