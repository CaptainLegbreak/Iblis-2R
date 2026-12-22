#include "D2Assert.h"
struct Skill_1401FF7E0 { char pad[0x16C]; unsigned calc; };
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char gap4[0x120];
    unsigned dwFlags;                       // 0x124
    unsigned dwFlagEx;                      // 0x128
    int nCastId;                            // 0x12C
    char gap130[0x8D];
    unsigned char tableIndex;               // 0x1BD
};
Skill_1401FF7E0* GetSkill_1401FF7E0(unsigned char,int); // 0x000000014006CD90
int sub_0000000140200DF0(D2UnitStrc*,int); // 0x0000000140200DF0
int Velocity(unsigned char,int,int); // 0x00000001402E4EE0
int Evaluate(unsigned char,D2UnitStrc*,unsigned,int,int); // 0x00000001402C1610
void sub_00000001401BB980(D2UnitStrc*owner,D2UnitStrc*unit,int missile,int altMissile,int skill,int level,int castId,int velocity); // 0x00000001401BB980
struct Tables{char pad[0x1160];int nMissiles;};struct D2DataTablesSlotStrc{Tables* tables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline Tables* DataTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables;}

// Fires the skill's missile ring from the unit, flagged as a skill missile while it is created.
// 0x00000001401FF7E0
int sub_00000001401FF7E0(D2UnitStrc* pUnit, int nSkillId, int nLevel)
{
    if (!pUnit || !(pUnit->dwFlagEx & 0x20000000))
        return 1;
    unsigned char nVersion = pUnit->tableIndex;
    unsigned nFlags = pUnit->dwFlags;
    Skill_1401FF7E0* pSkill = GetSkill_1401FF7E0(nVersion, nSkillId);
    if (!pSkill)
        return 0;
    int nMissile = sub_0000000140200DF0(pUnit, nSkillId);
    if (nMissile < 0 || nMissile >= DataTables(nVersion)->nMissiles)
        return 0;
    pUnit->dwFlags |= 0x40;
    int nVelocity = Velocity(nVersion, nMissile, nLevel) + Evaluate(nVersion, pUnit, pSkill->calc, nSkillId, nLevel);
    sub_00000001401BB980(pUnit, pUnit, nMissile, nSkillId, nSkillId, nLevel, pUnit->nCastId, nVelocity);
    if (nFlags & 0x40)
        pUnit->dwFlags |= 0x40;
    else
        pUnit->dwFlags &= ~0x40;
    return 1;
}
