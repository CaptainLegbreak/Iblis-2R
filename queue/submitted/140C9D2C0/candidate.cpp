union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* pCount);

typedef long long (*sub_0000000141C2D860_Fn)();
extern sub_0000000141C2D860_Fn g_0000000141C2D860;   // 0x0000000141C2D860

struct Unit;
Unit* sub_000000014006B290(unsigned int);   // 0x000000014006B290
int sub_000000014020E750(Unit* unit, int stat, unsigned short layer);   // 0x000000014020E750
static int g_PlayerIndex;   // 0x0000000141DD2314

struct Duration { long long ticks; };
struct TimePoint { long long ticks; };
struct Slider_140C9D470
{
    int nStat;                  // 0x00
    int nLimitStat;             // 0x04
    Unit* pPlayer;              // 0x08
    int nMinValue;              // 0x10
    char pad14[4];
    TimePoint nMinPos;          // 0x18
    int nMaxValue;              // 0x20
    char pad24[4];
    TimePoint nMaxPos;          // 0x28
    Duration tWindow;          // 0x30
    Duration tBack;            // 0x38
    bool bTwoWay;               // 0x40
};
int sub_0000000140C9D470(Slider_140C9D470* pSlider, long long nPos);   // 0x0000000140C9D470

inline unsigned long long GetCount() { _LARGE_INTEGER count; QueryPerformanceCounter(&count); return count.QuadPart; } inline unsigned long long GetTimeNs_140C9D2C0() { unsigned long long nCount = GetCount(); unsigned long long nFrequency = static_cast<unsigned long long>(g_0000000141C2D860()); return nCount / nFrequency * 1000000000 + nCount % nFrequency * 1000000000 / nFrequency; } 
static __forceinline Duration operator-(const TimePoint& a, const TimePoint& b) { Duration t = { a.ticks - b.ticks }; return t; }
static __forceinline TimePoint operator-(const TimePoint& a, const Duration& b) { TimePoint t = { a.ticks - b.ticks }; return t; }
static __forceinline bool operator>(const Duration& a, const Duration& b) { return a.ticks > b.ticks; }
static __forceinline Unit* GetPlayer() { return sub_000000014006B290(g_PlayerIndex); }
static __forceinline TimePoint GetNow() { TimePoint t = { (long long)GetTimeNs_140C9D2C0() }; return t; }

static __forceinline int UNITS_GetStat(Unit* pUnit, int nStat) { return sub_000000014020E750(pUnit, nStat, 0); }

struct InterpolatedStat : Slider_140C9D470
{
    __forceinline void Reset(TimePoint tNow, int nValue)
    {
        nMaxPos = tNow;
        nMinPos = nMaxPos;
        nMaxValue = nValue;
        nMinValue = nValue;
    }
    __forceinline void SetPlayer(Unit* p) { pPlayer = p; }
    __forceinline int GetValue() const
    {
        if (GetPlayer())
        {
            const int n = nStat;
            return UNITS_GetStat(GetPlayer(), n);
        }
        return 0;
    }
    __forceinline int GetMaxValue() const
    {
        if (GetPlayer())
        {
            const int n = nLimitStat;
            return UNITS_GetStat(GetPlayer(), n);
        }
        return 0;
    }
};

// Follows the player's stat over time: restarts on a new player, jumps when the stat drops (one-way sliders) and
// otherwise moves the slider from its last value.
// 0x0000000140C9D2C0
void sub_0000000140C9D2C0(InterpolatedStat* pSlider)
{
    const TimePoint tNow = GetNow();
    if (!GetPlayer())
    {
        pSlider->Reset(tNow, 0);
        return;
    }
    if (pSlider->pPlayer != GetPlayer())
    {
        pSlider->SetPlayer(GetPlayer());
        pSlider->Reset(tNow, pSlider->GetValue());
        return;
    }
    const int nValue = pSlider->GetValue();
    const int nLimit = pSlider->GetMaxValue();
    if (nLimit == 0)
        return;
    if (!pSlider->bTwoWay && nValue < pSlider->nMaxValue)
    {
        pSlider->Reset(tNow, nValue);
        return;
    }
    if (pSlider->nMaxValue != nValue)
    {
        pSlider->nMinValue = sub_0000000140C9D470(pSlider, tNow.ticks);
        if (tNow - pSlider->nMaxPos > pSlider->tWindow)
            pSlider->nMinPos = tNow - pSlider->tBack;
        else
            pSlider->nMinPos = pSlider->nMaxPos;
        pSlider->nMaxValue = nValue;
        pSlider->nMaxPos = tNow;
    }
}
