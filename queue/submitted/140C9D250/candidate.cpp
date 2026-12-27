// Gives the value that an interpolated stat shows now, or 0 when there is no player.
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct Unit;
struct Slider_140C9D470;
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
int sub_0000000140C9D470(Slider_140C9D470* pSlider, long long nPos);   // 0x0000000140C9D470

// Inlined across files (LTCG).
inline unsigned long long TicksToNanoseconds(unsigned long long nTicks)
{
    const unsigned long long nFrequency = g_0000000141C2D860();
    return nTicks / nFrequency * 1000000000 + nTicks % nFrequency * 1000000000 / nFrequency;
}

inline unsigned long long GetTicks()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    return tCounter.QuadPart;
}

inline unsigned long long TIME_GetNanoseconds()
{
    return TicksToNanoseconds(GetTicks());
}

// 0x0000000140C9D250
int sub_0000000140C9D250(Slider_140C9D470* pStat)
{
    if (sub_000000014006B290(g_PlayerIndex))
    {
        const unsigned long long nNow = TIME_GetNanoseconds();
        return sub_0000000140C9D470(pStat, nNow);
    }
    else
        return 0;
}
