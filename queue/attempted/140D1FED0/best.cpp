// iblis: std:c++17
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* pCount);

typedef long long (*sub_0000000141D1CA38_Fn)();
extern sub_0000000141D1CA38_Fn g_0000000141D1CA38;   // 0x0000000141D1CA38

struct Unit;
Unit* sub_0000000140073B10(int);   // 0x0000000140073B10
int sub_0000000140254590(Unit* unit, int stat, int layer);   // 0x0000000140254590
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct Slider_140D20080
{
    int nStat;                  // 0x00
    int nLimitStat;             // 0x04
    Unit* pPlayer;              // 0x08
    int nMinValue;              // 0x10
    char pad14[4];
    long long nMinPos;          // 0x18
    int nMaxValue;              // 0x20
    char pad24[4];
    long long nMaxPos;          // 0x28
    long long nWindow;          // 0x30
    long long nBack;            // 0x38
    bool bTwoWay;               // 0x40
};
int sub_0000000140D20080(Slider_140D20080* pSlider, long long nPos);   // 0x0000000140D20080

inline unsigned long long GetTimeNs_140D1FED0()
{
    _LARGE_INTEGER count;
    QueryPerformanceCounter(&count);
    unsigned long long nCount = count.QuadPart;
    unsigned long long nFrequency = static_cast<unsigned long long>(g_0000000141D1CA38());
    return nCount / nFrequency * 1000000000 + nCount % nFrequency * 1000000000 / nFrequency;
}

inline int GetPlayerStat_140D1FED0(int nStat)
{
    if (!sub_0000000140073B10(g_PlayerIndex))
        return 0;
    return sub_0000000140254590(sub_0000000140073B10(g_PlayerIndex), nStat, 0);
}

// Follows the player's stat over time: restarts on a new player, jumps when the stat drops (one-way sliders) and
// otherwise moves the slider from its last value.
// 0x0000000140D1FED0
void sub_0000000140D1FED0(Slider_140D20080* pSlider)
{
    long long nNow = GetTimeNs_140D1FED0();
    if (!sub_0000000140073B10(g_PlayerIndex))
    {
        pSlider->nMaxPos = nNow;
        pSlider->nMaxValue = 0;
        pSlider->nMinValue = 0;
        pSlider->nMinPos = nNow;
        return;
    }
    int nValue;
    if (pSlider->pPlayer != sub_0000000140073B10(g_PlayerIndex))
    {
        pSlider->pPlayer = sub_0000000140073B10(g_PlayerIndex);
        nValue = GetPlayerStat_140D1FED0(pSlider->nStat);
        pSlider->nMinValue = nValue;
        pSlider->nMinPos = nNow;
    }
    else
    {
        nValue = GetPlayerStat_140D1FED0(pSlider->nStat);
        if (!GetPlayerStat_140D1FED0(pSlider->nLimitStat))
            return;
        if (!pSlider->bTwoWay && pSlider->nMaxValue > nValue)
        {
            pSlider->nMinPos = nNow;
            pSlider->nMinValue = nValue;
        }
        else
        {
            if (pSlider->nMaxValue == nValue)
                return;
            pSlider->nMinValue = sub_0000000140D20080(pSlider, nNow);
            pSlider->nMinPos = nNow - pSlider->nMaxPos > pSlider->nWindow ? nNow - pSlider->nBack : pSlider->nMaxPos;
        }
    }
    pSlider->nMaxValue = nValue;
    pSlider->nMaxPos = nNow;
}
