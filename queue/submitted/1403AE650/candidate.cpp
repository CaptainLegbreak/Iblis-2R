#include "D2Assert.h"
#include "D2R/SkillLevel.h"

struct D2UnitStrc;

struct D2GameStrc;
struct D2StatListStrc;

struct D2SkillsTxtId
{
    short nSkillId;                         // 0x00
};

struct D2SkillStrc
{
    D2SkillsTxtId* pSkillsTxt;              // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char _unk0x10[0x14 - 0x10];
    unsigned int nFlags;                   // 0x14
    char _unk0x18[0x38 - 0x18];
    int nSkillLevel;                        // 0x38
    char _unk0x3C[0x44 - 0x3C];
    int nOwnerGUID;                         // 0x44
    char _unk0x48[0x4C - 0x48];
    int bExcludeFromHighest;                // 0x4C
};

struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
    char _unk0x08[0x18 - 0x08];
    D2SkillStrc* pUsedSkill;                // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
    char _unk0x0C[0xD8 - 0x0C];
    D2GameStrc* pUnkD8;                      // 0xD8
    char _unk0xE0[0x100 - 0xE0];
    D2SkillListStrc* pSkills;               // 0x100
    char _unk0x108[0x158 - 0x108];
    D2UnitStrc* pListNext;                  // 0x158
    char _unk0x160[0x1BD - 0x160];
    unsigned char nDataSet;                 // 0x1BD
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
D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);   // 0x0000000140377260
int sub_00000001402CD2F0(D2UnitStrc* pItem, int nSkillId, int nSkillLevel, int* pCharges, D2StatListStrc** ppStatList);   // 0x00000001402CD2F0
void sub_0000000140290070(D2UnitStrc* pUnit, unsigned int nItemGUID, int nSkillId, int nSkillLevel, int nCharges, int bUpdate);   // 0x0000000140290070

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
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

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitGUID)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppUnitList = sub_0000000140377260(nUnitType, pGame, nUnitGUID);
    if (!ppUnitList)
    {
        return nullptr;
    }

    for (D2UnitStrc* pUnit = *ppUnitList; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->dwUnitId == nUnitGUID)
        {
            return pUnit;
        }
    }
    return nullptr;
}

// Takes the charged skill in use away once the item that gave it has no charges left.
// 0x00000001403AE650
void sub_00000001403AE650(D2UnitStrc* pUnit)
{
    if (!pUnit || !pUnit->pSkills)
    {
        return;
    }

    D2SkillStrc* pSkill = pUnit->pSkills->pUsedSkill;
    if (!pSkill || !(pSkill->nFlags & 0x10))
    {
        return;
    }

    const int nItemGUID = pSkill->nOwnerGUID;
    if (nItemGUID == -1)
    {
        pSkill->nFlags &= ~0x10;
        return;
    }

    const int nSkillId = pSkill->pSkillsTxt->nSkillId;
    const int nSkillLevel = SKILLS_GetSkillLevel(pUnit, pSkill, 1);
    int nCharges = 0;
    D2StatListStrc* pStatList = nullptr;
    D2UnitStrc* pItem = SUNIT_GetServerUnit(pUnit->pUnkD8, 4, nItemGUID);
    if (pItem && sub_00000001402CD2F0(pItem, nSkillId, nSkillLevel, &nCharges, &pStatList) && nCharges <= 0)
    {
        sub_0000000140290070(pUnit, nItemGUID, nSkillId, nSkillLevel, 0, 1);
    }

    pSkill->nFlags &= ~0x10;
}
