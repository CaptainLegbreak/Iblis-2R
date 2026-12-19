struct Unit;
Unit* sub_0000000140073B10(int);   // 0x0000000140073B10
int sub_0000000140254590(Unit* unit, int stat, unsigned short layer);   // 0x0000000140254590
extern int g_0000000141EBE5EC;   // 0x0000000141EBE5EC

template <class T> inline const T& Clamp_140D20080(const T& tValue, const T& tLow, const T& tHigh)
{
    return tValue < tLow ? tLow : (tHigh < tValue ? tHigh : tValue);
}

inline int GetPlayerStat_140D20080(int nStat)
{
    if (!sub_0000000140073B10(g_0000000141EBE5EC))
        return 0;
    return sub_0000000140254590(sub_0000000140073B10(g_0000000141EBE5EC), nStat, 0);
}

struct Slider_140D20080
{
    char pad00[4];
    int nStat;                  // 0x04
    char pad08[8];
    int nMinValue;              // 0x10
    char pad14[4];
    long long nMinPos;          // 0x18
    int nMaxValue;              // 0x20
    char pad24[4];
    long long nMaxPos;          // 0x28
};

// Maps a position on the slider to a value between its ends, capped at the player's stat (0 with no player).
// 0x0000000140D20080
int sub_0000000140D20080(Slider_140D20080* pSlider, long long nPos)
{
    const double fRatio = (double)(nPos - pSlider->nMaxPos) / (double)(pSlider->nMaxPos - pSlider->nMinPos);
    const double fFraction = Clamp_140D20080(fRatio, 0.0, 1.0);
    const int nValue = (int)((pSlider->nMaxValue - pSlider->nMinValue) * fFraction) + pSlider->nMinValue;
    int nLimit = 0;
    if (sub_0000000140073B10(g_0000000141EBE5EC))
        nLimit = sub_0000000140254590(sub_0000000140073B10(g_0000000141EBE5EC), pSlider->nStat, 0);
    return Clamp_140D20080(nValue, 0, nLimit);
}
