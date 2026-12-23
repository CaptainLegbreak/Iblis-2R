// GFX_UpdateWeather
// Loosely after Iblis-Codex's GFX_UpdateWeather (1.14d 0x00473F50). D2R runs the weather as a four-step cycle on a timer
// drawn from the given seed, and turns it off on the levels listed in a table.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2DrlgLevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};

struct D2RoomExStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};

struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2RoomExStrc* data;                     // 0x18
};

struct WeatherLevel_1400C8CF0
{
    int nLevelId;                           // 0x00
    int unk0x04[3];
};

struct Settings_077F30
{
    char unk0x00[0x80];
    WeatherLevel_1400C8CF0* pEntries;       // 0x80
    unsigned long long nCount;             // 0x88
};

extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
extern int g_0000000141D6C360;   // 0x0000000141D6C360
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern int g_0000000141ED229C;   // 0x0000000141ED229C
extern int g_0000000141ED22CC;   // 0x0000000141ED22CC
extern int g_0000000141ED22D0[4];   // 0x0000000141ED22D0
extern float g_0000000141ED22FC;   // 0x0000000141ED22FC
extern unsigned int g_0000000141ED230C;   // 0x0000000141ED230C
extern unsigned int g_0000000141ED2344;   // 0x0000000141ED2344
extern int g_0000000141ED2348[4];   // 0x0000000141ED2348
extern unsigned int g_0000000141F68504;   // 0x0000000141F68504
extern unsigned int g_0000000141F68514;   // 0x0000000141F68514
extern const float g_00000001418222E4;   // 0x00000001418222E4

D2UnitStrc* sub_0000000140073B10(int nUnitId);   // 0x0000000140073B10
void sub_00000001400C7060();   // 0x00000001400C7060
void sub_00000001400C7290(int nState);   // 0x00000001400C7290
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

__forceinline D2UnitStrc* CUNIT_GetPlayerUnit()
{
    D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    D2_ASSERT(pPlayer);
    return pPlayer;
}

inline int WEATHER_IsLevelWithoutWeather()
{
    D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    if (!pPlayer)
        return 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom)
        return 0;
    const int nLevelId = pRoom->data->pLevel->nLevelId;
    for (WeatherLevel_1400C8CF0* pLevel = g_0000000141E11688->pEntries, *pEnd = pLevel + g_0000000141E11688->nCount; pLevel != pEnd; ++pLevel)
    {
        if (pLevel->nLevelId == nLevelId)
            return 1;
    }
    return 0;
}

// 0x00000001400C8CF0
void GFX_UpdateWeather(D2SeedStrc* pSeed)
{
    int nState = g_0000000141ED22CC;
    if (WEATHER_IsLevelWithoutWeather())
    {
        if (nState)
        {
            if (g_0000000141ED229C)
                return;
            g_0000000141ED22CC = 0;
            CUNIT_GetPlayerUnit();
            g_0000000141ED2344 = 0;
            return;
        }
    }
    else if (g_0000000141ED229C && nState != 2)
    {
        if (g_0000000141D6C360)
            return;
        g_0000000141ED22CC = 2;
        CUNIT_GetPlayerUnit();
        sub_00000001400C7060();
        return;
    }

    if (!g_0000000141F68514)
    {
        nState = nState + 1 == 4 ? 0 : nState + 1;
        const int nRange = g_0000000141ED22D0[nState];
        const int nBase = g_0000000141ED2348[nState];
        const unsigned int nRoll = SEED_RollLimitedRandomNumber(pSeed, nRange);
        g_0000000141F68504 = nRoll + nBase;
        g_0000000141F68514 = nRoll + nBase;
        sub_00000001400C7290(nState);
    }

    const unsigned int nTimer = --g_0000000141F68514;
    if (nState == 1)
        g_0000000141ED2344 = (g_0000000141F68504 - nTimer) * g_0000000141ED230C / g_0000000141F68504;
    else if (nState == 3)
        g_0000000141ED2344 = nTimer * g_0000000141ED230C / g_0000000141F68504;
    g_0000000141ED22FC = (float)(int)g_0000000141ED2344 * g_00000001418222E4;
}
