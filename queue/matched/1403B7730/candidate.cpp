#include "D2Assert.h"
struct StatList;
struct StatRecord;
int BaseStat(StatList*,int,StatRecord*); // 0x0000000140250EA0
struct Record_1400F94C0;
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
struct D2UnitStrc;
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0

struct D2GameStrc;
struct Missile_1403B7730
{
    char aUnknown00[0x14];
    float fSpeed;                           // 0x14
};
struct Skill_1403B7730
{
    short* pTxt;                            // 0x00
};
struct Skills_1403B7730
{
    char aUnknown00[0x18];
    Skill_1403B7730* pUsed;                 // 0x18
};
struct D2UnitStrc_1403B7730
{
    int nType;                              // 0x000
    char aUnknown004[0x010 - 0x004];
    Missile_1403B7730* pData;               // 0x010
    char aUnknown018[0x0D8 - 0x018];
    D2GameStrc* pGame;                      // 0x0D8
    char aUnknown0E0[0x100 - 0x0E0];
    Skills_1403B7730* pSkills;              // 0x100
    char aUnknown108[0x124 - 0x108];
    unsigned int nFlags;                    // 0x124
};
D2UnitStrc_1403B7730* sub_00000001403B7670(D2GameStrc* pGame, StatList* pStats);   // 0x00000001403B7670

inline int GetStat_1403B7730(unsigned char nVersion, StatList* pStats, int nStat)
{
    if (!pStats)
        return 0;
    Record_1400F94C0* pRecord = sub_00000001400F94C0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return BaseStat(pStats, nStat << 16, (StatRecord*)pRecord);
}

// Ends the state on the unit; when the skill it is using is the one the stats name, marks the unit, and speeds up the
// unit those stats belong to.
// 0x00000001403B7730
void sub_00000001403B7730(unsigned char nVersion, D2UnitStrc_1403B7730* pUnit, int nState, StatList* pStats)
{
    sub_000000014029D1C0((D2UnitStrc*)pUnit, nState, 0);
    const int nSkill = GetStat_1403B7730(nVersion, pStats, 350);
    D2_ASSERT(pUnit);
    if (pUnit->pSkills && pUnit->pSkills->pUsed && *pUnit->pSkills->pUsed->pTxt == nSkill)
        pUnit->nFlags |= 0x40;
    D2UnitStrc_1403B7730* pMissile = sub_00000001403B7670(pUnit->pGame, pStats);
    if (pMissile && pMissile->nType == 3 && pMissile->pData)
        pMissile->pData->fSpeed = 40.0f;
}
