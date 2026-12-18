// 0x000000014057E870  Source/D2Game/Skills/SkillMonst.cpp
// Adapted from Iblis-Codex's SKILLS_SrvSt49_Nest_EvilHutSpawner (1.14d, Source/D2Game/Skills/SkillMonst.cpp).

#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2SkillsTxt;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                     // +0x24
    int nParam2;                                     // +0x28
    int nParam3;                                     // +0x2C
    int nParam4;                                     // +0x30
    unsigned char quantity;                        // +0x34
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int D2GAME_GetSummonIdFromSkill(D2UnitStrc* pUnit, int bFromMonster, int nSkillId, int nSkillLevel, int* pSpawnMode, int* pX, int* pY);   // 0x0000000140433800
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
void COLLISION_SetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, int nMask);   // 0x0000000140363CF0
void SUNIT_SetUninterruptable(D2UnitStrc* pUnit, int bSetUninterruptable);   // 0x000000014048E820
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nArg);   // 0x000000014048B890

// 0x000000014057E870
int SKILLS_SrvSt49_Nest_EvilHutSpawner(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    if (!SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId))
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    int nSpawnMode;
    int nX;
    int nY;
    const int nSummonId = D2GAME_GetSummonIdFromSkill(pUnit, 1, nSkillId, nSkillLevel, &nSpawnMode, &nX, &nY);
    if (nSummonId < 0)
    {
#line 756 "D2Game\\src\\Skills\\SkillMonst.cpp"
        D2_ASSERT(false);
        return 0;
    }

    pSkill->nParam1 = nX;
    pSkill->nParam2 = nY;
    pSkill->nParam3 = nSummonId;
    pSkill->nParam4 = nSpawnMode;
    if (!pSkill->quantity)
    {
        pSkill->quantity = 1;
    }

    const int nRoomY = nY;
    const int nRoomX = nX;
    D2ActiveRoomStrc* pUnitRoom = UNITS_GetRoom(pUnit);
    D2ActiveRoomStrc* pRoom = COLLISION_GetRoomBySubTileCoordinates(pUnitRoom, nRoomX, nRoomY);
    COLLISION_SetMaskWithPattern(pRoom, nX, nY, 1, 0x100);
    SUNIT_SetUninterruptable(pUnit, 1);
    EVENT_DeleteEvent(pGame, pUnit, 1, 0);
    return 1;
}
