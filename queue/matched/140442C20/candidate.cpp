#include "D2Assert.h"
// Sets a unit's state with 0x14029D1C0, reads stat 0x15E from the given stat list, and marks the unit (flag 0x40 at
// +0x124) when its current skill's id equals that stat.
struct Record_1400F94C0;
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
struct StatList;
struct StatRecord;
int BaseStat(StatList*,int,StatRecord*); // 0x0000000140250EA0
struct D2UnitStrc;
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0

struct Skill_140442C20
{
    short* pData;                           // 0x00
};
struct SkillList_140442C20
{
    char pad00[0x18];
    Skill_140442C20* pCurrent;              // 0x18
};
struct Unit_140442C20
{
    char pad000[0x100];
    SkillList_140442C20* pSkills;           // 0x100
    char pad108[0x124 - 0x108];
    unsigned int dwFlags;                   // 0x124
};

inline int GetStat_140442C20(StatList* pStatList, unsigned char nVersion)
{
    if (!pStatList)
        return 0;
    Record_1400F94C0* pRecord = sub_00000001400F94C0(nVersion, 0x15E);
    if (!pRecord)
        return 0;
    return BaseStat(pStatList, 0x15E << 16, (StatRecord*)pRecord);
}

// 0x0000000140442C20
void sub_0000000140442C20(unsigned char nVersion, Unit_140442C20* pUnit, int nState, StatList* pStatList)
{
    sub_000000014029D1C0((D2UnitStrc*)pUnit, nState, 0);
    int nValue = GetStat_140442C20(pStatList, nVersion);
    D2_ASSERT(pUnit);
    SkillList_140442C20* pSkills = pUnit->pSkills;
    if (pSkills && pSkills->pCurrent && *pSkills->pCurrent->pData == nValue)
        pUnit->dwFlags |= 0x40;
}
