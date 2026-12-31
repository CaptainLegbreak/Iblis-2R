union _LARGE_INTEGER {
    long long QuadPart;
};
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860; // 0x0000000141C2D860

// Inlined across files (LTCG).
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

struct TimeStamp_1404D5F50
{
    unsigned long long nNanoseconds;
};

struct Updatable_1404D5F50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Update(); // 0x38
};

struct List_1404D5F50
{
    Updatable_1404D5F50** ppItems; // 0x00
    unsigned long long nItems;     // 0x08
};

// One 0xE0-byte timing record per frame slot; the first field is the time spent updating, in nanoseconds.
struct Timing_1404D5F50
{
    unsigned long long nUpdateTime; // 0x00
    char a08[0xD8];
};

extern bool g_0000000141DEF18F;               // 0x0000000141DEF18F
extern unsigned int g_0000000141C1C7A0;       // 0x0000000141C1C7A0
extern Timing_1404D5F50 g_0000000141C1C570[]; // 0x0000000141C1C570

// Updates every item (unless updates are suspended) and records how long that took for the current slot.
// 0x00000001404D5F50
void sub_00000001404D5F50(List_1404D5F50* pList)
{
    TimeStamp_1404D5F50 tStart;
    tStart.nNanoseconds = TIME_GetNanoseconds();
    const unsigned long long& nStart = tStart.nNanoseconds;
    if (!g_0000000141DEF18F)
    {
        Updatable_1404D5F50** ppEnd = pList->ppItems + pList->nItems;
        for (Updatable_1404D5F50** ppItem = pList->ppItems; ppItem != ppEnd; ++ppItem)
            (*ppItem)->Update();
    }
    const unsigned long long& nEnd = TIME_GetNanoseconds();
    g_0000000141C1C570[g_0000000141C1C7A0].nUpdateTime = nEnd - nStart;
}
