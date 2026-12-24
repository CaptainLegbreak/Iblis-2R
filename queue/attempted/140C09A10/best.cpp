#include <intrin.h>
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
struct Slot_140C0BAA0{char unknown[0x30];int state;char tail[4];};
struct SlotArray_140C0BAA0{Slot_140C0BAA0* data;unsigned long long count;};
void sub_00000001400651A0(SlotArray_140C0BAA0*,unsigned long long); // 0x00000001400651A0
struct Owner_140064230{void* unknown;SlotArray_140C0BAA0 slots;char gap[0x240];unsigned long long next;void* lock;bool active;Slot_140C0BAA0* Current(){if(!slots.count)sub_00000001400651A0(&slots,10);return slots.data+next;}};
Slot_140C0BAA0* sub_0000000140064230(Owner_140064230* self); // 0x0000000140064230

struct Manager_C84210;
Manager_C84210* sub_0000000140C088E0();   // 0x0000000140C088E0
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

// Inlined across files (LTCG); the verified body from 0x0000000140039410.
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

// The fields of the registry's session state read here.
struct Session_140C09A10
{
    char gap0[0x5081C8];
    unsigned int nValue;            // 0x5081C8
};

struct RegistryView_140C09A10
{
    char gap0[0x508578];
    int nState;                     // 0x508578
    char gap57C[0x14];
    Session_140C09A10* pSession;    // 0x508590
    char gap598[4];
    int nSubState;                  // 0x50859C
};

// The record taken from the manager's slot owner: a message with has-bits at +0x10.
struct Record_140C09A10
{
    char gap0[0x10];
    unsigned int nHasBits;          // 0x10
    char gap14[0xC];
    long long nElapsedMs;           // 0x20
    unsigned long long nValue;      // 0x28
};

struct Timer_140C09A10
{
    char gap0[0x38];
    unsigned long long nStartNs;    // 0x38
    bool bStarted;                  // 0x40
};

// Takes the manager's current record and fills in the milliseconds since the timer started (0 when it has not) and
// the session's value (0 unless the registry is in state 6 with a session and its sub-state is not 11).
// 0x0000000140C09A10
void sub_0000000140C09A10(Timer_140C09A10* pTimer)
{
    Record_140C09A10* pRecord = reinterpret_cast<Record_140C09A10*>(sub_0000000140064230(
        reinterpret_cast<Owner_140064230*>(reinterpret_cast<char*>(sub_0000000140C088E0()) + 0x2B08)));
    const unsigned long long nNow = TIME_GetNanoseconds();
    long long nElapsedMs = 0;
    if (pTimer->bStarted)
        nElapsedMs = (long long)(nNow - pTimer->nStartNs) / 1000000;
    unsigned int nValue = 0;
    RegistryView_140C09A10* pRegistry = reinterpret_cast<RegistryView_140C09A10*>(sub_0000000140B8B7B0());
    if (pRegistry->nState == 6 && pRegistry->pSession && pRegistry->nSubState != 11)
        nValue = pRegistry->pSession->nValue;
    pRecord->nHasBits |= 6;
    pRecord->nValue = nValue;
    pRecord->nElapsedMs = nElapsedMs;
}
