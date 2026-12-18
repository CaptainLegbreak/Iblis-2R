// 0x00000001404A7CF0  Source/D2Game/Ai/AiTactics.cpp
// D2R-only (AI tactics): has the unit use a skill (mode 14) on a target and point: refused for a skill id outside
// Skills.txt (its record count narrowed to int); sets the skill as the unit's used skill with a value D2RLoader's
// redirected call returns (sub_00000001404A7CF0_Unknown, original callee unknown), sets the path flag and changes
// mode (0x1404475C0, 0).
#include "D2Assert.h"

struct D2UnitStrc;
struct D2SkillStrc;
struct D2DynamicPathStrc;

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;                            // +0x106
};

struct D2DataTablesStrc
{
    char _unk0x0000[0x11B8];
    unsigned long long nSkillRecords;                // +0x11B8
};

struct D2MonsterModeEvent
{
    int nMode;                                         // +0x00
    D2UnitStrc* pUnit;                                 // +0x08
    D2UnitStrc* pOwner;                                // +0x10
    int nX;                                            // +0x18
    int nY;                                            // +0x1C
    long long nUnk20;                                  // +0x20
    long long nUnk28;                                  // +0x28
};

const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
// iblis: differs its definition (0x140300A90, submitted) takes the data flag as unsigned char (it zero-extends cl); unsigned int makes callers zero-extend again (MATCHING_LESSONS)
void sub_00000001404471E0_InitModeEvent(D2UnitStrc* pUnit, int nMode, D2MonsterModeEvent* pEvent); // 0x00000001404471E0
int sub_00000001404A7CF0_Unknown(D2GameStrc* pGame);
D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID); // 0x000000014033DCD0
void sub_000000014034F430(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nValue);   // 0x000000014034F430
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit); // 0x000000014034AE80
void sub_0000000140342890(D2DynamicPathStrc* pPath, bool bSet); // 0x0000000140342890
int sub_00000001404475C0_SetMode(D2GameStrc* pGame, D2MonsterModeEvent* pEvent, int nValue); // 0x00000001404475C0
// iblis: differs it returns int: this caller returns the result; the void declarations ignore it

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x00000001404A7CF0
int sub_00000001404A7CF0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, D2UnitStrc* pTarget, int nX, int nY)
{
    if (nSkillId < 0 || nSkillId >= NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nSkillRecords))
    {
        return 0;
    }

    D2MonsterModeEvent tEvent;
    sub_00000001404471E0_InitModeEvent(pUnit, 14, &tEvent);
    const int nValue = sub_00000001404A7CF0_Unknown(pGame);
    D2SkillStrc* pSkill = SKILLS_GetSkillById(pUnit, nSkillId, -1);
    sub_000000014034F430(pUnit, pSkill, nValue);
    sub_0000000140342890(sub_000000014034AE80(pUnit), true);
    tEvent.nX = nX;
    tEvent.nY = nY;
    tEvent.pOwner = pTarget;
    return sub_00000001404475C0_SetMode(pGame, &tEvent, 0);
}
