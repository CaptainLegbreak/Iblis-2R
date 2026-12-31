#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2ActiveRoomStrc;

struct Unit
{
    int dwUnitType;                         // 0x00
    char pad0x04[0x28 - 0x04];
    D2SeedStrc pSeed;                       // 0x28
};

struct D2DrlgLevelStrc
{
    char pad0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};

struct D2DrlgRoomStrc
{
    char pad0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};

struct D2ActiveRoomStrc
{
    char pad0x00[0x18];
    D2DrlgRoomStrc* data;              // 0x18
};

D2ActiveRoomStrc* UNITS_GetRoom(Unit* pUnit);   // 0x0000000140237CA0
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290

static int g_PlayerIndex;   // 0x0000000141DD2314
static int g_0000000141DE119C;   // 0x0000000141DE119C
static int g_0000000141DE2FE8;   // 0x0000000141DE2FE8
static int g_0000000141DE2FEC;   // 0x0000000141DE2FEC
static int g_0000000141DE3020;   // 0x0000000141DE3020
static unsigned int g_0000000141DE3034;   // 0x0000000141DE3034
static int g_0000000141DE3038;   // 0x0000000141DE3038
static int g_0000000141DE3050;   // 0x0000000141DE3050
static int g_0000000141DE3054;   // 0x0000000141DE3054
static unsigned int g_0000000141DE306C;   // 0x0000000141DE306C
static int g_0000000141DE30A0;   // 0x0000000141DE30A0

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nNew = pSeed->nLowSeed * 0x6AC690C5ull + pSeed->nHighSeed;
    pSeed->nHighSeed = (unsigned int)(nNew >> 32);
    pSeed->nLowSeed = (unsigned int)nNew;
    return (unsigned int)nNew;
}

inline int SEED_RollLimitedRandomNumber(D2SeedStrc* const& pSeed, const int& nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

static inline int GetPlayerLevelId_1400AFBE0()
{
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (pPlayer)
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
        if (pRoom)
            return pRoom->data->pLevel->nLevelId;
    }
    return 0;
}

// Sets the Act 5 area's view settings for the level the player is in (some picked with the player's seed).
// 0x00000001400AFBE0
void sub_00000001400AFBE0()
{
    int nLevelId = GetPlayerLevelId_1400AFBE0();
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    D2_ASSERT(pPlayer);
    switch (nLevelId)
    {
    case 109:
    case 110:
    case 111:
    case 112:
    {
        g_0000000141DE2FEC = 0x2A;
        g_0000000141DE2FE8 = 0x2A;
        g_0000000141DE3054 = 0xAA;
        g_0000000141DE3050 = 0xAA;
        int nValue = SEED_RollLimitedRandomNumber(&pPlayer->pSeed, 56);
        g_0000000141DE3034 = nValue + 0x20;
        g_0000000141DE306C = nValue + 0x20;
        break;
    }
    case 117:
    {
        g_0000000141DE2FE8 = 0xAA;
        g_0000000141DE3050 = 0x38;
        g_0000000141DE2FEC = 0x1C;
        g_0000000141DE3054 = 0x38;
        int nValue = SEED_RollLimitedRandomNumber(&pPlayer->pSeed, 112);
        g_0000000141DE3034 = nValue + 0x20;
        g_0000000141DE306C = nValue + 0x20;
        break;
    }
    case 120:
    case 121:
    case 137:
        g_0000000141DE2FE8 = 0x1C;
        g_0000000141DE3050 = 0x1C;
        g_0000000141DE2FEC = 0x1C;
        g_0000000141DE3054 = 0x1C;
        g_0000000141DE30A0 = 0x1C;
        g_0000000141DE3038 = 0x1C;
        g_0000000141DE3034 = 0x100;
        g_0000000141DE306C = 0x100;
        break;
    default:
        g_0000000141DE306C = g_0000000141DE3034;
        g_0000000141DE119C = g_0000000141DE3020 ? 0 : SEED_RollLimitedRandomNumber(&pPlayer->pSeed, 1);
        break;
    }
}
