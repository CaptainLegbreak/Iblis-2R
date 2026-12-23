#include "D2Assert.h"

struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
};

struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    char pad08[0x38 - 0x08];
    int nSkillLevel;                        // 0x38
    char pad3C[0x44 - 0x3C];
    int nOwnerGUID;                         // 0x44
};

struct Unit
{
    char pad00[0x1BD];
    unsigned char tableIndex;               // 0x1BD
};

struct D2DataTablesStrc
{
    char pad00[0x1500];
    int* pLimit_1500;                       // 0x1500
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

int sub_0000000140292180(Unit* pUnit, D2SkillStrc* pSkill, bool bOther);   // 0x0000000140292180
// iblis: differs registry prototype takes (Game_140291B00*, Entry_140291B00*, int); the call passes a unit, its skill and a byte flag

// Primary D2Common SKILLS_GetSkillLevel, inlined: the level with bonuses, held between 0 and the skill level limit.
static __forceinline int GetSkillLevel(Unit* pUnit, D2SkillStrc* pSkill)
{
    if (!pUnit || !pSkill)
        return 0;
    int nLevel = pSkill->nSkillLevel;
    if (pSkill->nOwnerGUID == -1)
        nLevel += sub_0000000140292180(pUnit, pSkill, false);
    D2_ASSERT(pUnit->tableIndex >= 1 && pUnit->tableIndex <= 3);
    int* pMax = g_aDataTables[pUnit->tableIndex].pDataTables->pLimit_1500;
    int nResult = nLevel > 0 ? nLevel : 0;
    if (nResult < *pMax)
        return nResult;
    // non-original: volatile read, keeps the original's second load behind the branch
    return *(int volatile*)pMax;
}

// 0x00000001404BFA00
int sub_00000001404BFA00(Unit* pUnit, D2SkillStrc* pSkill)
{
    if (!pSkill)
        return 0;
    const unsigned short nId = pSkill->pSkillsTxt->nSkillId;
    if (nId == 0x3B || nId == 0x38)
        return 1;
    if (nId == 0x33 && GetSkillLevel(pUnit, pSkill) > 3)
        return 1;
    if (nId == 0x1B && GetSkillLevel(pUnit, pSkill) > 7)
        return 1;
    return 0;
}
