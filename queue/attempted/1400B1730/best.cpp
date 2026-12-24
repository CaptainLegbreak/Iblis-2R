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

struct WeatherLevel_1400B1730
{
    int nLevelId;                           // 0x00
    int unk0x04[3];
};

struct Settings_077F30
{
    char unk0x00[0x80];
    WeatherLevel_1400B1730* pEntries;       // 0x80
    unsigned long long nCount;             // 0x88
};

extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern int g_0000000141C7D154;   // 0x0000000141C7D154
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern int g_0000000141DE2FC4;   // 0x0000000141DE2FC4
extern int g_0000000141DE2FF4;   // 0x0000000141DE2FF4
extern int g_0000000141DE2FF8[4];   // 0x0000000141DE2FF8
extern float g_0000000141DE3024;   // 0x0000000141DE3024
extern unsigned int g_0000000141DE3034;   // 0x0000000141DE3034
extern unsigned int g_0000000141DE306C;   // 0x0000000141DE306C
extern int g_0000000141DE3070[4];   // 0x0000000141DE3070
extern unsigned int g_0000000141E79284;   // 0x0000000141E79284
extern unsigned int g_0000000141E79294;   // 0x0000000141E79294
extern const float g_0000000141735624;   // 0x0000000141735624

D2UnitStrc* sub_000000014006B290(int nUnitId);   // 0x000000014006B290
void sub_00000001400AFBE0();   // 0x00000001400AFBE0
void sub_00000001400AFE10(int nState);   // 0x00000001400AFE10
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0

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
    D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex);
    D2_ASSERT(pPlayer);
    return pPlayer;
}

inline int WEATHER_IsLevelWithoutWeather()
{
    D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer)
        return 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom)
        return 0;
    const int nLevelId = pRoom->data->pLevel->nLevelId;
    for (WeatherLevel_1400B1730* pLevel = g_0000000141D22448->pEntries, *pEnd = pLevel + g_0000000141D22448->nCount; pLevel != pEnd; ++pLevel)
    {
        if (pLevel->nLevelId == nLevelId)
            return 1;
    }
    return 0;
}

// 0x00000001400B1730
void GFX_UpdateWeather(D2SeedStrc* pSeed)
{
    int nState = g_0000000141DE2FF4;
    if (WEATHER_IsLevelWithoutWeather())
    {
        if (nState)
        {
            if (g_0000000141DE2FC4)
                return;
            g_0000000141DE2FF4 = 0;
            CUNIT_GetPlayerUnit();
            g_0000000141DE306C = 0;
            return;
        }
    }
    else if (g_0000000141DE2FC4 && nState != 2)
    {
        if (g_0000000141C7D154)
            return;
        g_0000000141DE2FF4 = 2;
        CUNIT_GetPlayerUnit();
        sub_00000001400AFBE0();
        return;
    }

    if (!g_0000000141E79294)
    {
        nState = nState + 1 == 4 ? 0 : nState + 1;
        const int nRange = g_0000000141DE2FF8[nState];
        const int nBase = g_0000000141DE3070[nState];
        const unsigned int nRoll = SEED_RollLimitedRandomNumber(pSeed, nRange);
        g_0000000141E79284 = nRoll + nBase;
        g_0000000141E79294 = nRoll + nBase;
        sub_00000001400AFE10(nState);
    }

    const unsigned int nTimer = --g_0000000141E79294;
    if (nState == 1)
        g_0000000141DE306C = (g_0000000141E79284 - nTimer) * g_0000000141DE3034 / g_0000000141E79284;
    else if (nState == 3)
        g_0000000141DE306C = nTimer * g_0000000141DE3034 / g_0000000141E79284;
    g_0000000141DE3024 = (float)(int)g_0000000141DE306C * g_0000000141735624;
}
