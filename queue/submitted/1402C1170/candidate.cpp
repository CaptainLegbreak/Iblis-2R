#include "D2Assert.h"
#include "D2R/SkillLevel.h"

struct D2SkillsTxtId
{
    short nSkillId;                         // 0x00
};

struct D2SkillStrc
{
    D2SkillsTxtId* pSkillsTxt;              // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char _unk0x10[0x38 - 0x10];
    int nSkillLevel;                        // 0x38
    char _unk0x3C[0x44 - 0x3C];
    int nOwnerGUID;                         // 0x44
    char _unk0x48[0x4C - 0x48];
    int bExcludeFromHighest;                // 0x4C
};

struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};

struct D2UnitStrc
{
    char _unk0x00[0x100];
    D2SkillListStrc* pSkills;               // 0x100
    char _unk0x108[0x1BD - 0x108];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2SkillCalcContextStrc
{
    char _unk0x00[0x28];
    D2UnitStrc* pUnit;                      // 0x28
};

struct D2DataTablesStrc
{
    char _unk0x00[0x1500];
    int* pLimit_1500;                       // 0x1500
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
int sub_0000000140292180(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x0000000140292180
// iblis: differs the same object, seen through the types this unit names
int sub_000000014028DCD0(unsigned char nVersion, D2UnitStrc* pUnit, unsigned char nParam, int nSkillId, int nSkillLevel);   // 0x000000014028DCD0
// iblis: differs the same object, seen through the types this unit names

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline D2SkillStrc* SKILLS_GetHighestLevelSkillFromSkillId(D2UnitStrc* pUnit, const int& nSkillId)
{
    if (!pUnit->pSkills)
    {
        return nullptr;
    }

    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    if (!pSkill)
    {
        return nullptr;
    }
    D2SkillStrc* pHighestLevelSkill = nullptr;
    for (; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->bExcludeFromHighest == 0)
        {
            if (!pHighestLevelSkill)
            {
                pHighestLevelSkill = pSkill;
            }
            else if (pSkill->nOwnerGUID == -1)
            {
                pHighestLevelSkill = pSkill;
            }
            else if (pHighestLevelSkill->nOwnerGUID != -1 && pSkill->nSkillLevel > pHighestLevelSkill->nSkillLevel)
            {
                pHighestLevelSkill = pSkill;
            }
        }
    }
    return pHighestLevelSkill;
}

inline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int bBonus)
{
    if (!pUnit || !pSkill)
    {
        return 0;
    }

    int nLevel = pSkill->nSkillLevel;
    if (bBonus && pSkill->nOwnerGUID == -1)
    {
        nLevel += sub_0000000140292180(pUnit, pSkill, 0);
    }
    return SKILLS_CapSkillLevel(nLevel, DATATBLS_GetDataTables(pUnit->nDataSet));
}

// A skill calculation's callback: a parameter of another skill, at the level the other unit of the calculation has it.
// 0x00000001402C1170
int sub_00000001402C1170(unsigned char nDataSet, int nSkillId, int nParam, int nUnused, D2SkillCalcContextStrc* pContext)
{
    if (!pContext)
    {
        return 0;
    }

    D2UnitStrc* pUnit = pContext->pUnit;
    int nLevel = 0;
    if (pUnit)
    {
        D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkillFromSkillId(pUnit, nSkillId);
        if (pSkill)
        {
            nLevel = SKILLS_GetSkillLevel(pUnit, pSkill, 1);
        }
    }
    return sub_000000014028DCD0(nDataSet, pUnit, static_cast<unsigned char>(nParam), nSkillId, nLevel);
}
