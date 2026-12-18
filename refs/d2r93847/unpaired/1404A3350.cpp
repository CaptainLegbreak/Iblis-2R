// 0x00000001404A3350  Source/D2Game/Ai/AiThink.cpp
// Adapted from Iblis-Codex AITHINK_TryTeleportAway (1.14d, Source/D2Game/Ai/AiThink.cpp) and D2MOO (MIT): a hurt or
// cornered monster with the teleport AI flag rolls to blink to a free spot nearby (not into town), healing a little
// first when it is low on life.
#include "D2Assert.h"

struct D2AiControlStrc;
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;                     // +0x00
    char _unk0x08[0x18];
    int nTargetDistance;                             // +0x20
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                           // +0x00
    unsigned int nHighSeed;                          // +0x04
};

int sub_000000014034C2C0(D2UnitStrc* pUnit);   // 0x000000014034C2C0
int sub_0000000140597440(D2AiControlStrc* pAiControl, int nFlag);   // 0x0000000140597440
D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
int sub_00000001401A2D90(D2UnitStrc* pUnit);   // 0x00000001401A2D90
short sub_0000000140105470(unsigned char nDataSet, int nMonster);   // 0x0000000140105470
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
int sub_000000014010AD70(unsigned char nDataSet, int nClassId, int nFlag);   // 0x000000014010AD70
int sub_000000014034A220(D2UnitStrc* pUnit);   // 0x000000014034A220
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void* sub_00000001402EFAC0(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x00000001402EFAC0
int sub_0000000140509CC0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, void* pCoordList, int nMonster, int* pX, int* pY, int nArg);   // 0x0000000140509CC0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
int DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0750
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x00000001402F4D20
void sub_00000001402F34F0(D2UnitStrc* pUnit, int nStatId, int nValue, int nLayer);   // 0x00000001402F34F0
int sub_00000001404A7BC0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY, unsigned char nFlags);   // 0x00000001404A7BC0
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

static __forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}

static __forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % nMax;
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

// 0x00000001404A3350
int AITHINK_TryTeleportAway(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    if (sub_000000014034C2C0(pUnit))
    {
        return 0;
    }

    if (!sub_0000000140597440(pAiTickParam->pAiControl, 0x20))
    {
        return 0;
    }

    if ((int)(SEED_RollRandomNumber(UNITS_GetSeed(pUnit)) % 100) >= 40)
    {
        return 0;
    }

    const short nId = sub_0000000140105470(pGame->nDataSet, sub_00000001401A2D90(pUnit));
#line 840 "D2Game\\src\\Ai\\AiThink.cpp"
    const int nClassId = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
    struct { int nBaseId; int bNoHeal; } tLocals;
    tLocals.bNoHeal = sub_000000014010AD70(pGame->nDataSet, nClassId, 1);
    tLocals.nBaseId = nId;
    if (tLocals.nBaseId == 10 || tLocals.nBaseId == 345 || tLocals.nBaseId == 557)
    {
        tLocals.bNoHeal = 1;
    }

    const int nLifePct = sub_000000014034A220(pUnit);
    if (nLifePct >= 30)
    {
        if (tLocals.bNoHeal)
        {
            return 0;
        }

        if ((unsigned int)pAiTickParam->nTargetDistance >= 10)
        {
            return 0;
        }
    }

    if ((int)(SEED_RollRandomNumber(UNITS_GetSeed(pUnit)) % 100) < 15)
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        void* pCoordList = sub_00000001402EFAC0(pRoom, UNITS_GetClientX(pUnit), UNITS_GetClientY(pUnit));
        int nX;
        int nY;
        if (sub_0000000140509CC0(pGame, pRoom, pCoordList, tLocals.nBaseId, &nX, &nY, 0))
        {
            D2ActiveRoomStrc* pTargetRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
            if (pTargetRoom && !DUNGEON_IsRoomInTown(pTargetRoom))
            {
                if (nLifePct < 30)
                {
                    if ((int)(SEED_RollRandomNumber(UNITS_GetSeed(pUnit)) % 100) < 25 && !STATES_CheckState(pUnit, 52))
                    {
                        int nHeal = STATLIST_UnitGetStatValue(pUnit, 12, 0) << 8;
                        const int nLife = STATLIST_UnitGetStatValue(pUnit, 6, 0);
                        const int nMaxLife = STATLIST_GetMaxLifeFromUnit(pUnit);
                        if (nLife + nHeal > nMaxLife)
                        {
                            nHeal = nMaxLife - nLife;
                        }
    
                        sub_00000001402F34F0(pUnit, 6, nHeal, 0);
                    }
                }

                sub_00000001404A7BC0(pGame, pUnit, 4, 0xB8, nullptr, nX, nY, 0);
                return 1;
            }
        }
    }

    return 0;
}
