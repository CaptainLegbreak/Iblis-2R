// argument 5 of sub_0000000140293F90 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
#include "D2Assert.h"

struct D2SkillsTxt
{
    short nSkillId;                         // 0x000
    char unk0x02[0x62];
    unsigned char nPassiveType;             // 0x064
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    int nMode;                              // 0x10
    char unk0x14[0x24];
    int nSkillLevel;                        // 0x38
    char unk0x3C[0x8];
    int nOwnerGUID;                         // 0x44
    char unk0x48[0x4];
    int nVariant;                           // 0x4C
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x08[0xF8];
    D2SkillListStrc* pSkills;               // 0x100
};
struct StatList;
struct Record_1400F94C0;
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250EA0(StatList* pStatList, int nKey, Record_1400F94C0* pRecord);   // 0x0000000140250EA0

inline int STATLIST_GetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, unsigned short nLayer)
{
    if (!pStatList)
        return 0;
    Record_1400F94C0* pRecord = sub_00000001400F94C0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250EA0(pStatList, nStat << 16 | nLayer, pRecord);
}

int sub_00000001403B04B0(D2UnitStrc* pUnit, int nState, int bSelf);   // 0x00000001403B04B0
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
struct Unit2D69D0;
void sub_0000000140293F90(Unit2D69D0* pUnit, int* pType, int* pClassId, int* pMode, int nUnused);   // 0x0000000140293F90
// iblis: differs the callee takes a fifth argument, which the image never sets; the other units leave it out

inline D2SkillStrc* SKILLS_GetHighestLevelSkillFromUnitAndId(D2UnitStrc* pUnit, int nSkillId, int nVariant)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    if (!pSkill)
        return nullptr;
    D2SkillStrc* pBest = nullptr;
    do
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nVariant == nVariant)
        {
            if (!pBest)
                pBest = pSkill;
            else if (pSkill->nOwnerGUID == -1)
                pBest = pSkill;
            else if (pBest->nOwnerGUID != -1 && pSkill->nSkillLevel > pBest->nSkillLevel)
                pBest = pSkill;
        }
        pSkill = pSkill->pNextSkill;
    } while (pSkill);
    return pBest;
}

// Gives the mode a unit's animations are kept under; some monsters and players use another one's.
inline void UNITS_GetAnimMode(D2UnitStrc* pUnit, int* pMode)
{
    if (pUnit->dwUnitType != 0)
    {
        int nType = pUnit->dwUnitType;
        int nClassId = pUnit->dwClassId;
        // the image doesn't set the fifth argument; 1 is what a solved caller passes
        sub_0000000140293F90(reinterpret_cast<Unit2D69D0*>(pUnit), &nType, &nClassId, pMode, 0);
    }
}

// State callback: the state ends, and the skill that gave it goes back to its ordinary mode.
// 0x0000000140466BC0
void sub_0000000140466BC0(unsigned char nVersion, D2UnitStrc* pUnit, int nState, StatList* pStatList)
{
    sub_00000001403B04B0(pUnit, nState, 1);
    if (!pStatList)
        return;
    D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkillFromUnitAndId(pUnit, STATLIST_GetStatValue(nVersion, pStatList, 0x15E, 0), 0);
    if (!pSkill)
        return;
    int nMode = 10;
    UNITS_GetAnimMode(pUnit, &nMode);
    if ((unsigned int)nMode <= 32)
        pSkill->nMode = nMode;
    sub_000000014029D1C0(pUnit, nState, 0);
}
