// 0x0000000140579D30  D2Game\src\Skills\SkillMonst.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo104_DiabPrison (1.14d 0x005CD5D0). D2R asserts the summon id is valid and
// reads the target object's type and id through path accessors.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;
struct D2SkillsTxt;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int D2GAME_GetSummonIdFromSkill(D2UnitStrc* pUnit, int bFromMonster, int nSkillId, int nSkillLevel, int* pSpawnMode, int* pX, int* pY);   // 0x0000000140433800
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
int PATH_GetTargetX(const D2DynamicPathStrc* pPath);   // 0x0000000140341CC0
int PATH_GetTargetY(const D2DynamicPathStrc* pPath);   // 0x0000000140341CD0
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int sub_00000001402F0750(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0750
void sub_0000000140493760(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, D2UnitStrc* pTarget, int nMonsterId, short nFlags);   // 0x0000000140493760

// 0x0000000140579D30
int sub_0000000140579D30(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    if (!SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId))
    {
        return 0;
    }

    int nSpawnMode;
    const int nSummonId = D2GAME_GetSummonIdFromSkill(pUnit, 0, nSkillId, nSkillLevel, &nSpawnMode, nullptr, nullptr);
    if (nSummonId < 0)
    {
#line 1955 "D2Game\\src\\Skills\\SkillMonst.cpp"
        D2_ASSERT(false);
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        D2DynamicPathStrc* pPath = sub_000000014034AE80(pUnit);
        if (!pPath || PATH_GetTargetY(pPath) != 2)
        {
            return 0;
        }

        pTarget = SUNIT_GetServerUnit(pGame, 2, PATH_GetTargetX(pPath));
        if (!pTarget)
        {
            return 0;
        }
    }

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pTarget);
    if (!pRoom || sub_00000001402F0750(pRoom))
    {
        return 0;
    }

    sub_0000000140493760(pGame, UNITS_GetRoom(pTarget), 0, 0, pTarget, (short)nSummonId, 0);
    return 1;
}
