#include "D2Assert.h"

struct D2SkillsTxt
{
    short nSkillId;                         // 0x000
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char pad10[0x3C];
    int nOwnerGUID;                         // 0x4C
    char pad50[4];
    int bDisabled;                          // 0x54
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char pad008[0x100 - 8];
    D2SkillListStrc* pSkills;               // 0x100
    char pad108[0x1BD - 0x108];
    unsigned char nVersion;                 // 0x1BD
};
struct D2DataTablesStrc
{
    char pad0000[0x11B8];
    int nSkillCount;              // 0x11B8
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

struct Record_1400670E0
{
    char pad000[0x1C4];
    short nSkill[8];                        // 0x1C4
};
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0

struct SkillFilter_14046FA80
{
    char pad00[0x18];
    int nSource;                            // 0x18
    char pad1C[8];
    int nWeight;                            // 0x24
    unsigned char nKind;                    // 0x28
};
struct Item_1404721E0
{
    void* pSkill = nullptr;                 // 0x00
    int n08 = 0;                            // 0x08
    int n0C = 0;                            // 0x0C
    int n10 = 0x80000000;                   // 0x10
    int n14 = -1;                           // 0x14
    int n18 = 0;                            // 0x18
    int nWeight = 16;                       // 0x1C
    int n20 = 0;                            // 0x20
    unsigned char nKind = 0;                // 0x24
    bool b25 = false;                       // 0x25
};
struct Vector_1404721E0
{
    Item_1404721E0* pItems;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline void Clear() { nCount = 0; }
    void PushBack(const Item_1404721E0& tValue);   // 0x00000001404721E0
};

// The function's own closure: what it needs of the caller, by reference.
struct AddSkill_14046FA80
{
    D2UnitStrc*& pUnit;                     // 0x00
    const SkillFilter_14046FA80& tFilter;   // 0x08
    const unsigned char& nVersion;          // 0x10
    Vector_1404721E0& tItems;               // 0x18

    __declspec(noalias) void sub_000000014046FCA0(D2SkillStrc* pSkill) const;   // 0x000000014046FCA0
};

inline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nVersion;
}
inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}
inline int DATATBLS_GetSkillCount(unsigned char nVersion)
{
    return DATATBLS_GetDataTables(nVersion)->nSkillCount;
}
inline D2SkillListStrc* UNITS_GetSkillList(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pSkills;
}
inline D2SkillStrc* SKILLS_GetFirstSkill(D2SkillListStrc* pSkills)
{
    if (!pSkills)
        return nullptr;
    return pSkills->pFirstSkill;
}
inline D2SkillStrc* SKILLS_GetNextSkill(D2SkillStrc* pSkill)
{
    if (!pSkill)
        return nullptr;
    return pSkill->pNextSkill;
}
inline D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    D2SkillListStrc* pSkills = UNITS_GetSkillList(pUnit);
    if (!pSkills)
        return nullptr;
    for (D2SkillStrc* pSkill = pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
            return pSkill;
    }
    return nullptr;
}

// __declspec(noalias) on the two member declarations stands for what the link knew of them; it is not original.
// Collects the skills a unit can choose from: a monster's own eight, or the ones in its skill list.
// 0x000000014046FA80
void sub_000000014046FA80(D2UnitStrc* pUnit, const SkillFilter_14046FA80& tFilter, Vector_1404721E0& tItems)
{
    tItems.Clear();
    if (tFilter.nKind)
    {
        Item_1404721E0 tItem;
        tItem.b25 = true;
        tItem.nWeight = tFilter.nWeight;
        tItem.nKind = tFilter.nKind;
        tItems.PushBack(tItem);
    }
    const unsigned char nVersion = UNITS_GetVersion(pUnit);
    const AddSkill_14046FA80 AddSkill = { pUnit, tFilter, nVersion, tItems };
    switch (tFilter.nSource)
    {
    case 0:
        for (int i = 0; i < 8; ++i)
        {
            Record_1400670E0* pRecord = sub_00000001400670E0(nVersion, UNITS_GetClassId(pUnit));
            if (pRecord->nSkill[i] > -1)
            {
                const int nSkillId = pRecord->nSkill[i];
                if (nSkillId < DATATBLS_GetSkillCount(nVersion))
                {
                    D2SkillStrc* pSkill = SKILLS_GetSkillById(pUnit, pRecord->nSkill[i], -1);
                    if (pSkill)
                        AddSkill.sub_000000014046FCA0(pSkill);
                }
            }
        }
        break;
    case 1:
    case 2:
    {
        D2SkillListStrc* pSkills = UNITS_GetSkillList(pUnit);
        if (pSkills)
        {
            for (D2SkillStrc* pSkill = SKILLS_GetFirstSkill(pSkills); pSkill; pSkill = SKILLS_GetNextSkill(pSkill))
            {
                if (pSkill->bDisabled == 0 && (tFilter.nSource == 2 || pSkill->nOwnerGUID == -1))
                    AddSkill.sub_000000014046FCA0(pSkill);
            }
        }
        break;
    }
    }
}
