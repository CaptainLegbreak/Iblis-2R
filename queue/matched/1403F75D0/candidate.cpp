#include "D2Assert.h"
// Sets a unit's state with 0x1402554A0, reads stat 0x15E from the given stat list, and marks the unit (flag 0x40 at
// +0x124) when its current skill's id equals that stat.
struct Record_1400DD5D0;
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
struct StatList;
struct StatRecord;
int BaseStat(StatList*,int,StatRecord*); // 0x000000014020BB00
struct D2UnitStrc;
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0

struct Skill_1403F75D0
{
    short* pData;                           // 0x00
};
struct SkillList_1403F75D0
{
    char pad00[0x18];
    Skill_1403F75D0* pCurrent;              // 0x18
};
struct Unit_1403F75D0
{
    char pad000[0x100];
    SkillList_1403F75D0* pSkills;           // 0x100
    char pad108[0x124 - 0x108];
    unsigned int dwFlags;                   // 0x124
};

inline int GetStat_1403F75D0(StatList* pStatList, unsigned char nVersion)
{
    if (!pStatList)
        return 0;
    Record_1400DD5D0* pRecord = sub_00000001400DD5D0(nVersion, 0x15E);
    if (!pRecord)
        return 0;
    return BaseStat(pStatList, 0x15E << 16, (StatRecord*)pRecord);
}

// 0x00000001403F75D0
void sub_00000001403F75D0(unsigned char nVersion, Unit_1403F75D0* pUnit, int nState, StatList* pStatList)
{
    sub_00000001402554A0((D2UnitStrc*)pUnit, nState, 0);
    int nValue = GetStat_1403F75D0(pStatList, nVersion);
    D2_ASSERT(pUnit);
    SkillList_1403F75D0* pSkills = pUnit->pSkills;
    if (pSkills && pSkills->pCurrent && *pSkills->pCurrent->pData == nValue)
        pUnit->dwFlags |= 0x40;
}
