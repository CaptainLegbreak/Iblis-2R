union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

// Inlined across files (LTCG).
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

struct Updatable_1405447F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Update();      // 0x38
};

struct List_1405447F0
{
    Updatable_1405447F0** ppItems;      // 0x00
    unsigned long long nItems;          // 0x08
};

// One 0xE0-byte timing record per frame slot; the first field is the time spent updating, in nanoseconds.
struct Timing_1405447F0
{
    unsigned long long nUpdateTime;     // 0x00
    char a08[0xD8];
};

extern bool g_0000000141EDE58A;   // 0x0000000141EDE58A
extern unsigned int g_0000000141D0B970;   // 0x0000000141D0B970
extern Timing_1405447F0 g_0000000141D0B740[];   // 0x0000000141D0B740

// Updates every item (unless updates are suspended) and records how long that took for the current slot.
// 0x00000001405447F0
void sub_00000001405447F0(List_1405447F0* pList)
{
    const unsigned long long nStart = TIME_GetNanoseconds();
    if (!g_0000000141EDE58A)
    {
        Updatable_1405447F0** ppEnd = pList->ppItems + pList->nItems;
        for (Updatable_1405447F0** ppItem = pList->ppItems; ppItem != ppEnd; ++ppItem)
            (*ppItem)->Update();
    }
    const unsigned long long nEnd = TIME_GetNanoseconds();
    g_0000000141D0B740[g_0000000141D0B970].nUpdateTime = nEnd - nStart;
}
