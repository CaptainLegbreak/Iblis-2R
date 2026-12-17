// Adapted from Iblis-Codex OBJECTS_OperateFunction05_Barrel (1.14d, Source/D2Game/Objects/ObjMode.cpp) and D2MOO (MIT).
#include "D2Assert.h"

struct D2UnitStrc;
struct D2SkillStrc;
struct D2SeedStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
    D2SeedStrc* pSeed;                               // +0x18
    int nObjectIdx;                                  // +0x20
};

struct D2ObjectsTxt
{
    char _unk0x00[0x98];
    int dwFrameCnt[8];                               // +0x98
};

int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax);   // 0x0000000140153B00
D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, unsigned int nOwnerGUID);   // 0x000000014033DCD0
// iblis: differs an unsigned GUID keeps the caller's mov r8d, -1 (as 0x14033E1E0's callers)
int SKILLS_GetSkillMode(D2SkillStrc* pSkill);   // 0x000000014033D900
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
void StartModeID(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2SkillStrc* pSkill, int nMode, int nUnitType, int nTargetGUID, int bAllowReEnter, int nUnk);   // 0x000000014042D020
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
unsigned short sub_0000000140512BF0(D2ObjOperateFnStrc* pOp);   // 0x0000000140512BF0
void sub_00000001405930B0(D2ObjOperateFnStrc* pOp, int nQuality);   // 0x00000001405930B0
void sub_0000000140594460(D2ObjOperateFnStrc* pOp, int nMonsterId, int nCount);   // 0x0000000140594460

// 0x000000014058E890
int OBJECTS_OperateFunction05_Barrel(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject))
    {
        return 0;
    }

#line 2716 "D2Game\\src\\Objects\\ObjMode.cpp"
    D2_ASSERT(UNITS_GetUnitType(pOp->hPlayer) == 0);
    D2SkillStrc* pSkill = SKILLS_GetSkillById(pOp->hPlayer, 1, -1);
    if (pSkill)
    {
        const int nObjectGUID = UNITS_GetUnitId(pOp->hObject, "D2Game\\src\\Objects\\ObjMode.cpp", 2718);
        StartModeID(pOp->pGame, pOp->hPlayer, pSkill, SKILLS_GetSkillMode(pSkill), 2, nObjectGUID, 0, 0);
    }

    UNITS_ChangeAnimMode(pOp->hObject, 1);
    if (SEED_RollLimitedRandomNumber(pOp->pSeed, 10000) & 0xFFFFE000)
    {
        sub_0000000140594460(pOp, sub_0000000140512BF0(pOp), 8);
    }

    if ((unsigned int)SEED_RollLimitedRandomNumber(pOp->pSeed, 100) <= 20)
    {
        sub_00000001405930B0(pOp, 0);
    }

    const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pOp->pGame->nDataSet, pOp->nObjectIdx);
    EVENT_SetEvent(pOp->pGame, pOp->hObject, 1, pOp->pGame->dwGameFrame + 1 + ((unsigned int)pObjectsTxtRecord->dwFrameCnt[1] >> 8), 0, 0, 0);
#line 2727 "D2Game\\src\\Objects\\ObjMode.cpp"
    D2_ASSERT(UNITS_GetUnitMode(pOp->hObject) != 0);
    return 1;
}
