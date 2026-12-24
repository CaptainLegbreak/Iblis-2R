#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2ActiveRoomStrc;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char pad0x04[0x28 - 0x04];
    D2SeedStrc tSeed;                       // 0x28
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
    D2DrlgRoomStrc* pDrlgRoom;              // 0x18
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
D2UnitStrc* sub_000000014006B290(int nId);   // 0x000000014006B290

extern int g_0000000141DD2314;   // 0x0000000141DD2314
extern int g_0000000141DE119C;   // 0x0000000141DE119C
extern int g_0000000141DE2FE8;   // 0x0000000141DE2FE8
extern int g_0000000141DE2FEC;   // 0x0000000141DE2FEC
extern int g_0000000141DE3020;   // 0x0000000141DE3020
extern int g_0000000141DE3034;   // 0x0000000141DE3034
extern int g_0000000141DE3038;   // 0x0000000141DE3038
extern int g_0000000141DE3050;   // 0x0000000141DE3050
extern int g_0000000141DE3054;   // 0x0000000141DE3054
extern int g_0000000141DE306C;   // 0x0000000141DE306C
extern int g_0000000141DE30A0;   // 0x0000000141DE30A0

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = pSeed->nLowSeed * 1791398085ULL + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}

inline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

static inline int GetPlayerLevelId_1400AFBE0()
{
    D2UnitStrc* pPlayer = sub_000000014006B290(g_0000000141DD2314);
    if (pPlayer)
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
        if (pRoom)
            return pRoom->pDrlgRoom->pLevel->nLevelId;
    }
    return 0;
}

// Sets the Act 5 area's view settings for the level the player is in (some picked with the player's seed).
// 0x00000001400AFBE0
void sub_00000001400AFBE0()
{
    int nLevelId = GetPlayerLevelId_1400AFBE0();
    D2UnitStrc* pPlayer = sub_000000014006B290(g_0000000141DD2314);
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
        int nValue = SEED_RollLimitedRandomNumber(&pPlayer->tSeed, 56);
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
        int nValue = SEED_RollLimitedRandomNumber(&pPlayer->tSeed, 112);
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
        if (!g_0000000141DE3020)
            g_0000000141DE119C = SEED_RollLimitedRandomNumber(&pPlayer->tSeed, 1);
        break;
    }
}
