// iblis: std:c++17
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* pCount);

typedef long long (*sub_0000000141C2D860_Fn)();
extern sub_0000000141C2D860_Fn g_0000000141C2D860;   // 0x0000000141C2D860

struct Unit;
Unit* sub_000000014006B290(int);   // 0x000000014006B290
int sub_000000014020E750(Unit* unit, int stat, int layer);   // 0x000000014020E750
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct Slider_140C9D470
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
int sub_0000000140C9D470(Slider_140C9D470* pSlider, long long nPos);   // 0x0000000140C9D470

inline unsigned long long GetTimeNs_140C9D2C0()
{
    _LARGE_INTEGER count;
    QueryPerformanceCounter(&count);
    unsigned long long nCount = count.QuadPart;
    unsigned long long nFrequency = static_cast<unsigned long long>(g_0000000141C2D860());
    return nCount / nFrequency * 1000000000 + nCount % nFrequency * 1000000000 / nFrequency;
}

inline int GetPlayerStat_140C9D2C0(int nStat)
{
    if (!sub_000000014006B290(g_PlayerIndex))
        return 0;
    return sub_000000014020E750(sub_000000014006B290(g_PlayerIndex), nStat, 0);
}

// Follows the player's stat over time: restarts on a new player, jumps when the stat drops (one-way sliders) and
// otherwise moves the slider from its last value.
// 0x0000000140C9D2C0
void sub_0000000140C9D2C0(Slider_140C9D470* pSlider)
{
    long long nNow = GetTimeNs_140C9D2C0();
    if (!sub_000000014006B290(g_PlayerIndex))
    {
        pSlider->nMaxPos = nNow;
        pSlider->nMaxValue = 0;
        pSlider->nMinValue = 0;
        pSlider->nMinPos = nNow;
        return;
    }
    int nValue;
    if (pSlider->pPlayer != sub_000000014006B290(g_PlayerIndex))
    {
        pSlider->pPlayer = sub_000000014006B290(g_PlayerIndex);
        nValue = GetPlayerStat_140C9D2C0(pSlider->nStat);
        pSlider->nMinValue = nValue;
        pSlider->nMinPos = nNow;
    }
    else
    {
        nValue = GetPlayerStat_140C9D2C0(pSlider->nStat);
        if (!GetPlayerStat_140C9D2C0(pSlider->nLimitStat))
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
            pSlider->nMinValue = sub_0000000140C9D470(pSlider, nNow);
            pSlider->nMinPos = nNow - pSlider->nMaxPos > pSlider->nWindow ? nNow - pSlider->nBack : pSlider->nMaxPos;
        }
    }
    pSlider->nMaxValue = nValue;
    pSlider->nMaxPos = nNow;
}
