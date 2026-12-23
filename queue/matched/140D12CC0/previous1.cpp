// When each of the two watched objects is in state 2 and its timer (+0x168 / +0x170) has run for at least the
// interval at +0x178 (in milliseconds), clears its flag in the shared state; runs 0x1400A34A0 if either was cleared.
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* pCount);

typedef long long (*sub_0000000141D1CA38_Fn)();
extern sub_0000000141D1CA38_Fn g_0000000141D1CA38;   // 0x0000000141D1CA38

struct State_140158B10
{
    bool b00;                                   // 0x00
    bool bActive;                               // 0x01
};
extern State_140158B10* g_00000001419EB828;   // 0x00000001419EB828

void* sub_00000001400AAAE0();   // 0x00000001400AAAE0
// iblis: differs this unit's own types for the same values
void* sub_00000001400AAC00();   // 0x00000001400AAC00
// iblis: differs this unit's own types for the same values
unsigned char sub_0000000140823E40(void* pObject);   // 0x0000000140823E40
// iblis: differs this caller compares only al with 2, so the result is a byte here; other units declare int
void sub_00000001400A34A0();   // 0x00000001400A34A0

inline long long Now_140D12CC0()
{
    _LARGE_INTEGER count;
    QueryPerformanceCounter(&count);
    unsigned long long nCount = count.QuadPart;
    unsigned long long nFrequency = static_cast<unsigned long long>(g_0000000141D1CA38());
    return nCount / nFrequency * 1000000000 + nCount % nFrequency * 1000000000 / nFrequency;
}

struct Watcher_140D12CC0
{
    char pad000[0x168];
    long long nFirstStart;                      // 0x168
    long long nSecondStart;                     // 0x170
    int nIntervalMs;                            // 0x178
};

// 0x0000000140D12CC0
void sub_0000000140D12CC0(Watcher_140D12CC0* pWatcher)
{
    bool bChanged = false;
    if (sub_0000000140823E40(sub_00000001400AAAE0()) == 2)
    {
        struct { long long v; } nInterval = { pWatcher->nIntervalMs * 1000000ll };
        long long nNow = Now_140D12CC0();
        if (nNow - pWatcher->nFirstStart >= nInterval.v)
        {
            g_00000001419EB828->b00 = false;
            bChanged = true;
        }
    }
    if (sub_0000000140823E40(sub_00000001400AAC00()) == 2)
    {
        struct { long long v; } nInterval = { pWatcher->nIntervalMs * 1000000ll };
        long long nNow = Now_140D12CC0();
        if (nNow - pWatcher->nSecondStart >= nInterval.v)
        {
            g_00000001419EB828->bActive = false;
            bChanged = true;
        }
    }
    if (bChanged)
        sub_00000001400A34A0();
}
