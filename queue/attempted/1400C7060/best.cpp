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

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10

extern int g_0000000141EBE5EC;   // 0x0000000141EBE5EC
extern int g_0000000141ED2274;   // 0x0000000141ED2274
extern int g_0000000141ED22C0;   // 0x0000000141ED22C0
extern int g_0000000141ED22C4;   // 0x0000000141ED22C4
extern int g_0000000141ED22F8;   // 0x0000000141ED22F8
extern int g_0000000141ED230C;   // 0x0000000141ED230C
extern int g_0000000141ED2310;   // 0x0000000141ED2310
extern int g_0000000141ED2328;   // 0x0000000141ED2328
extern int g_0000000141ED232C;   // 0x0000000141ED232C
extern int g_0000000141ED2344;   // 0x0000000141ED2344
extern int g_0000000141ED2378;   // 0x0000000141ED2378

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

static inline int GetPlayerLevelId_1400C7060()
{
    D2UnitStrc* pPlayer = sub_0000000140073B10(g_0000000141EBE5EC);
    if (pPlayer)
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
        if (pRoom)
            return pRoom->pDrlgRoom->pLevel->nLevelId;
    }
    return 0;
}

// Sets the Act 5 area's view settings for the level the player is in (some picked with the player's seed).
// 0x00000001400C7060
void sub_00000001400C7060()
{
    int nLevelId = GetPlayerLevelId_1400C7060();
    D2UnitStrc* pPlayer = sub_0000000140073B10(g_0000000141EBE5EC);
    D2_ASSERT(pPlayer);
    switch (nLevelId)
    {
    case 109:
    case 110:
    case 111:
    case 112:
    {
        g_0000000141ED22C4 = 0x2A;
        g_0000000141ED22C0 = 0x2A;
        g_0000000141ED232C = 0xAA;
        g_0000000141ED2328 = 0xAA;
        int nValue = SEED_RollLimitedRandomNumber(&pPlayer->tSeed, 56);
        g_0000000141ED230C = nValue + 0x20;
        g_0000000141ED2344 = nValue + 0x20;
        break;
    }
    case 117:
    {
        g_0000000141ED22C0 = 0xAA;
        g_0000000141ED2328 = 0x38;
        g_0000000141ED22C4 = 0x1C;
        g_0000000141ED232C = 0x38;
        int nValue = SEED_RollLimitedRandomNumber(&pPlayer->tSeed, 112);
        g_0000000141ED230C = nValue + 0x20;
        g_0000000141ED2344 = nValue + 0x20;
        break;
    }
    case 120:
    case 121:
    case 137:
        g_0000000141ED22C0 = 0x1C;
        g_0000000141ED2328 = 0x1C;
        g_0000000141ED22C4 = 0x1C;
        g_0000000141ED232C = 0x1C;
        g_0000000141ED2378 = 0x1C;
        g_0000000141ED2310 = 0x1C;
        g_0000000141ED230C = 0x100;
        g_0000000141ED2344 = 0x100;
        break;
    default:
        g_0000000141ED2344 = g_0000000141ED230C;
        if (!g_0000000141ED22F8)
            g_0000000141ED2274 = SEED_RollLimitedRandomNumber(&pPlayer->tSeed, 1);
        break;
    }
}
