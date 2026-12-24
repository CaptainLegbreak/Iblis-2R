#include "D2Assert.h"
struct StatList;
struct StatRecord;
int BaseStat(StatList*,int,StatRecord*); // 0x000000014020BB00
struct Record_1400DD5D0;
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
struct D2UnitStrc;
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0

struct D2GameStrc;
struct Missile_14036BA00
{
    char aUnknown00[0x14];
    float fSpeed;                           // 0x14
};
struct Skill_14036BA00
{
    short* pTxt;                            // 0x00
};
struct Skills_14036BA00
{
    char aUnknown00[0x18];
    Skill_14036BA00* pUsed;                 // 0x18
};
struct D2UnitStrc_14036BA00
{
    int nType;                              // 0x000
    char aUnknown004[0x010 - 0x004];
    Missile_14036BA00* pData;               // 0x010
    char aUnknown018[0x0D8 - 0x018];
    D2GameStrc* pGame;                      // 0x0D8
    char aUnknown0E0[0x100 - 0x0E0];
    Skills_14036BA00* pSkills;              // 0x100
    char aUnknown108[0x124 - 0x108];
    unsigned int nFlags;                    // 0x124
};
D2UnitStrc_14036BA00* sub_000000014036B940(D2GameStrc* pGame, StatList* pStats);   // 0x000000014036B940

inline int GetStat_14036BA00(unsigned char nVersion, StatList* pStats, int nStat)
{
    if (!pStats)
        return 0;
    Record_1400DD5D0* pRecord = sub_00000001400DD5D0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return BaseStat(pStats, nStat << 16, (StatRecord*)pRecord);
}

// Ends the state on the unit; when the skill it is using is the one the stats name, marks the unit, and speeds up the
// unit those stats belong to.
// 0x000000014036BA00
void sub_000000014036BA00(unsigned char nVersion, D2UnitStrc_14036BA00* pUnit, int nState, StatList* pStats)
{
    sub_00000001402554A0((D2UnitStrc*)pUnit, nState, 0);
    const int nSkill = GetStat_14036BA00(nVersion, pStats, 350);
    D2_ASSERT(pUnit);
    if (pUnit->pSkills && pUnit->pSkills->pUsed && *pUnit->pSkills->pUsed->pTxt == nSkill)
        pUnit->nFlags |= 0x40;
    D2UnitStrc_14036BA00* pMissile = sub_000000014036B940(pUnit->pGame, pStats);
    if (pMissile && pMissile->nType == 3 && pMissile->pData)
        pMissile->pData->fSpeed = 40.0f;
}
