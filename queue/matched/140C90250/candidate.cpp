// When each of the two watched objects is in state 2 and its timer (+0x168 / +0x170) has run for at least the
// interval at +0x178 (in milliseconds), clears its flag in the shared state; runs 0x140092BA0 if either was cleared.
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* pCount);

typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

struct State_14012DB00
{
    bool b00;                                   // 0x00
    bool bActive;                               // 0x01
};
extern State_14012DB00* g_00000001418FC7B8;   // 0x00000001418FC7B8

void* sub_0000000140099F10();   // 0x0000000140099F10
// iblis: differs this unit's own types for the same values
void* sub_000000014009A030();   // 0x000000014009A030
// iblis: differs this unit's own types for the same values
unsigned char sub_00000001407B2D20(void* pObject);   // 0x00000001407B2D20
// iblis: differs this caller compares only al with 2, so the result is a byte here; other units declare int
void sub_0000000140092BA0();   // 0x0000000140092BA0

inline long long Now_140C90250()
{
    _LARGE_INTEGER count;
    QueryPerformanceCounter(&count);
    unsigned long long nCount = count.QuadPart;
    unsigned long long nFrequency = static_cast<unsigned long long>(g_0000000141C2D860());
    return nCount / nFrequency * 1000000000 + nCount % nFrequency * 1000000000 / nFrequency;
}

struct Watcher_140C90250
{
    char pad000[0x168];
    long long nFirstStart;                      // 0x168
    long long nSecondStart;                     // 0x170
    int nIntervalMs;                            // 0x178
};

// 0x0000000140C90250
void sub_0000000140C90250(Watcher_140C90250* pWatcher)
{
    bool bChanged = false;
    if (sub_00000001407B2D20(sub_0000000140099F10()) == 2)
    {
        struct { long long v; } nInterval = { pWatcher->nIntervalMs * 1000000ll };
        long long nNow = Now_140C90250();
        if (nNow - pWatcher->nFirstStart >= nInterval.v)
        {
            g_00000001418FC7B8->b00 = false;
            bChanged = true;
        }
    }
    if (sub_00000001407B2D20(sub_000000014009A030()) == 2)
    {
        struct { long long v; } nInterval = { pWatcher->nIntervalMs * 1000000ll };
        long long nNow = Now_140C90250();
        if (nNow - pWatcher->nSecondStart >= nInterval.v)
        {
            g_00000001418FC7B8->bActive = false;
            bChanged = true;
        }
    }
    if (bChanged)
        sub_0000000140092BA0();
}
