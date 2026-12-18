// 0x0000000140599940  D2Game\src\Ai\AiColossal.cpp
// D2R-only (Colossal AI). Summon tactic of a Colossal Ancient: with its configured skill (record +0x1C6) and fewer
// than the record's maximum (+0xB2) summons out, waits a random delay (+0xB8..+0xBE plus nDelay) on AI timer 1;
// when the timer runs out spawns missile 528 at the Ancient's position (checked against missiles.txt, CmnAccess
// line 963), uses the skill (mode +0x1D5) and counts one more use for this Ancient (0x14059C5E0).
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;
struct D2SeedStrc;

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;                            // +0x106
};

struct D2StaticPathStrc
{
    unsigned char pad00[0x10];
    int nX;                                            // +0x10
    int nY;                                            // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                           // +0x00
    unsigned char pad04[0x38 - 0x04];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;
    };
};

struct D2SkillStrc
{
    unsigned char pad00[0x34];
    unsigned char quantity;                            // +0x34
};

struct D2DataTablesStrc
{
    unsigned char pad0x000[0xF60];
    unsigned long long nMonStats;                      // +0xF60
};

struct ColossalRecord
{
    char _unk0x000[0xB2];
    short nMaxSummons;                                 // +0xB2
    char _unk0x0B4[0xB8 - 0xB4];
    short nDelayMin;                                   // +0xB8
    char _unk0x0BA[0xBE - 0xBA];
    short nDelayMax;                                   // +0xBE
    char _unk0x0C0[0x1C6 - 0xC0];
    short nSkillId;                                    // +0x1C6
    char _unk0x1C8[0x1D5 - 0x1C8];
    unsigned char nSkillMode;                          // +0x1D5
};

struct AiTickParam
{
    char _unk0x00[0x28];
    ColossalRecord* record;                            // +0x28
};

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
// iblis: differs its definition (0x140300A90, submitted) takes the data flag as unsigned char (it zero-extends cl); unsigned int makes callers zero-extend again (MATCHING_LESSONS)

static __forceinline int MissilesTxtIndex(unsigned char nDataSet, int nMissile)
{
#line 963 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(nMissile < NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nMonStats));
    if (nMissile < NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nMonStats))
        return nMissile;
    return -1;
}

int AI_MonsterHasConfiguredSkill(D2UnitStrc*, int); // 0x0000000140596CA0
D2SeedStrc* sub_000000014034A1E0_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
int sub_000000014059C550(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014059C550
// iblis: differs the caller passes the unit in rdx as well (mov rdx, rsi before the call)
D2SkillStrc* sub_000000014033DD40_GetSkill(D2UnitStrc* pUnit, int nSkillId, int nUnused);   // 0x000000014033DD40
int sub_00000001404A4E40(D2UnitStrc* pUnit, int nTimer);   // 0x00000001404A4E40
int sub_0000000140599F10(D2SeedStrc* pSeed, int nMin, int nMax);   // 0x0000000140599F10
void sub_00000001404A5B90(D2UnitStrc* pUnit, int nTimer, int nValue);   // 0x00000001404A5B90
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int sub_00000001405A7B70(unsigned char nDataSet, int nMissile, D2ActiveRoomStrc* pRoom, int nX, int nY, int nFlags);   // 0x00000001405A7B70
int sub_00000001404A7BC0(D2GameStrc*, D2UnitStrc*, int, int, D2UnitStrc*, int, int, bool); // 0x00000001404A7BC0
void sub_000000014059C5E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nAmount);   // 0x000000014059C5E0

// 0x0000000140599940
int sub_0000000140599940(D2GameStrc* pGame, D2UnitStrc* pUnit, AiTickParam* pAiTick, int nDelay)
{
    ColossalRecord* pRecord = pAiTick->record;
    if (!AI_MonsterHasConfiguredSkill(pUnit, pRecord->nSkillId))
        return 0;

    D2SeedStrc* pSeed = sub_000000014034A1E0_GetSeed(pUnit);
    const int nMaxSummons = pRecord->nMaxSummons;
    const int nSummons = sub_000000014059C550(pGame, pUnit);
    sub_000000014033DD40_GetSkill(pUnit, pRecord->nSkillId, 0)->quantity = 1;
    if (nSummons >= nMaxSummons)
        return 0;

    const int nTimer = sub_00000001404A4E40(pUnit, 1);
    if (!nTimer)
    {
        const int nDelayMin = pRecord->nDelayMin;
        sub_00000001404A5B90(pUnit, 1, sub_0000000140599F10(pSeed, nDelayMin, pRecord->nDelayMax) + nDelay);
        return 0;
    }

    if (nTimer > nDelay)
        return 0;

    sub_00000001404A5B90(pUnit, 1, 0);

#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    int nY;
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        nY = pUnit->pStaticPath->nY;
        break;
    default:
        nY = pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
        break;
    }

    int nX;
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        nX = pUnit->pStaticPath->nX;
        break;
    default:
        nX = pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
        break;
    }

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!sub_00000001405A7B70(pGame->nDataSet, MissilesTxtIndex(pGame->nDataSet, 528), pRoom, nX, nY, 0))
        return 0;

    if (!sub_00000001404A7BC0(pGame, pUnit, pRecord->nSkillMode, pRecord->nSkillId, nullptr, 0, 0, false))
        return 0;

    sub_000000014059C5E0(pGame, pUnit, 1);
    return 1;
}
