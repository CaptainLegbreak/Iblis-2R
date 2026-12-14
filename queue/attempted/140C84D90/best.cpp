union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* pCount);

typedef long long (*sub_0000000141D1CA38_Fn)();
extern sub_0000000141D1CA38_Fn g_0000000141D1CA38;   // 0x0000000141D1CA38

// The steady clock's current time in nanoseconds.
inline long long Now()
{
    _LARGE_INTEGER count;
    QueryPerformanceCounter(&count);
    unsigned long long nCount = count.QuadPart;
    unsigned long long nFrequency = static_cast<unsigned long long>(g_0000000141D1CA38());
    return nCount / nFrequency * 1000000000 + nCount % nFrequency * 1000000000 / nFrequency;
}

struct Manager_C84210
{
    char pad0[0x648];
    char tEntry[0x80];     // 0x648
};

struct Settings_140C84D90
{
    char pad0[0x10];
    unsigned int nFlags;                    // 0x10
    char pad14[0x38 - 0x14];
    long long nElapsedMs;                   // 0x38
};

struct Timer_140C84D90
{
    char pad0[0x18];
    long long nStart;                       // 0x18, nanoseconds
};

Manager_C84210* sub_0000000140C84210();   // 0x0000000140C84210
Settings_140C84D90* sub_00000001400A3670(void* pEntry);   // 0x00000001400A3670

// Stores the milliseconds elapsed since the timer started into its settings entry and marks it set.
// 0x0000000140C84D90
void sub_0000000140C84D90(Timer_140C84D90* pTimer)
{
    long long nElapsedMs = (Now() - pTimer->nStart) / 1000000;
    Settings_140C84D90* pSettings = sub_00000001400A3670(sub_0000000140C84210()->tEntry);
    pSettings->nFlags |= 0x10;
    pSettings->nElapsedMs = nElapsedMs;
}
