#include "D2R/SkillLevel.h"
#include "D2Assert.h"

struct D2SkillsTxtStrc
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxtStrc* pSkillsTxt;            // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char unk0x10[0x30];
    int nSkillLevel;                        // 0x40
    char unk0x44[0x08];
    int nOwnerGUID;                         // 0x4C
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2UnitStrc
{
    char unk0x00[0x100];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0xB5];
    unsigned char nVersion;                 // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x00[0x14E0];
    int* pLimit_1500;                       // 0x14E0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

int SKILLS_GetBonusSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x000000014024B130
// iblis: differs this unit declares it on its own view of the same types

static __forceinline D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkill, int nOwner)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pSkills) return nullptr; for (D2SkillStrc* p = pUnit->pSkills->pFirstSkill; p; p = p->pNextSkill) { if (p->pSkillsTxt->nSkillId == nSkill && p->nOwnerGUID == nOwner) return p; } return nullptr;
}

static __forceinline D2DataTablesStrc* GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

static __forceinline int GetTotalLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, bool bBonus)
{
    int nLevel = pSkill->nSkillLevel;
    if (bBonus)
        nLevel += SKILLS_GetBonusSkillLevel(pUnit, pSkill, 0);
    return nLevel;
}

// Whether the unit has the skill only through bonuses: with them it has levels, and without them none.
// 0x00000001401CE030
bool sub_00000001401CE030(D2UnitStrc* pUnit, int nSkill)
{
    D2SkillStrc* pSkill = SKILLS_GetSkillById(pUnit, nSkill, -1);
    if (!pSkill)
        return false;
    const int nLevel = GetTotalLevel(pUnit, pSkill, pSkill->nOwnerGUID == -1); const unsigned char nVersion = pUnit->nVersion;
    // The limit is read once for both caps, so the header gets a view that holds just that pointer.
    D2DataTablesStrc tView; D2DataTablesStrc* pTables = &tView; tView.pLimit_1500 = GetDataTables(nVersion)->pLimit_1500;
    return SKILLS_CapSkillLevel(nLevel, pTables) && !SKILLS_CapSkillLevel(pSkill->nSkillLevel, pTables);
}
