// 0x000000014057BA20  Source/D2Game/Skills/SkillMonst.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo087_MaggotLay (1.14d, Source/D2Game/SKILLS/SkillMonst.cpp) and D2MOO (MIT):
// lays the skill's summon one step from the caster, on the side the direction table picks for its target.
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;
struct D2SkillsTxt;

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

extern const unsigned char g_0000000141D3E630[8];   // 0x0000000141D3E630

int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int D2GAME_GetSummonIdFromSkill(D2UnitStrc* pUnit, int bFromMonster, int nSkillId, int nSkillLevel, int* pSpawnMode, int* pX, int* pY);   // 0x0000000140433800
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int UNITS_GetDirectionToPoint(const D2UnitStrc* pUnit, int nToX, int nToY);   // 0x0000000140349B70
unsigned char sub_00000001403AEB30(unsigned char nDirection);   // 0x00000001403AEB30
void sub_00000001403AEB40(unsigned char nDirection, int* pOffsetX, int* pOffsetY);   // 0x00000001403AEB40
void UNITS_ClearActionFrame(D2UnitStrc* pUnit);   // 0x0000000140348910
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2UnitStrc* SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nAnimMode, int nMaxSearchRings, short nFlags);   // 0x0000000140492CF0
void sub_000000014034E8D0(D2UnitStrc* pUnit, int nValue);   // 0x000000014034E8D0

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

// 0x000000014057BA20
int SKILLS_SrvDo087_MaggotLay(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    if (!SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId))
    {
        return 0;
    }

    int nSpawnMode;
    const int nSummonId = D2GAME_GetSummonIdFromSkill(pUnit, 1, nSkillId, nSkillLevel, &nSpawnMode, nullptr, nullptr);
    if (nSummonId < 0)
    {
#line 308 "D2Game\\src\\Skills\\SkillMonst.cpp"
        D2_ASSERT(false);
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 0;
    }

    const unsigned char nDirection = static_cast<unsigned char>(UNITS_GetDirectionToPoint(pUnit, UNITS_GetClientX(pTarget), UNITS_GetClientY(pTarget)));
    const unsigned char nIndex = sub_00000001403AEB30(nDirection) & 7;
    int nOffsetX;
    int nOffsetY;
    sub_00000001403AEB40(g_0000000141D3E630[nIndex], &nOffsetX, &nOffsetY);
    const int nX = UNITS_GetClientX(pUnit) + nOffsetX;
    const int nY = UNITS_GetClientY(pUnit) + nOffsetY;
    UNITS_ClearActionFrame(pUnit);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    D2UnitStrc* pSummon = SpawnMonster(pGame, pRoom, nX, nY, nSummonId, nSpawnMode, -1, 0);
    if (!pSummon)
    {
        return 0;
    }

    sub_000000014034E8D0(pSummon, 1);
    return 1;
}
