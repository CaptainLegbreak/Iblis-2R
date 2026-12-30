#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2SkillRecordStrc
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillRecordStrc* pSkillsTxt;          // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char unk0x10[0x4];
    int nFlags;                            // 0x14
    char unk0x18[0x34];
    int nOwnerGUID;                         // 0x4C
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    char unk0x10[0x18];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0xD0];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1C];
    unsigned int nFlags;                   // 0x124
    unsigned int secondaryFlags;            // 0x128
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
};
struct D2UnitKeyStrc
{
    int nUnitType;                          // 0x00
    int nUnitGUID;                          // 0x04
};
struct Record_1401B7560
{
    char unk0x000[0x88];
    int dwAuraCalc[4];                      // 0x088
    char unk0x098[0x1E];
    short nItemType;                        // 0x0B6
    unsigned char nItemCheck;               // 0x0B8
    char unk0x0B9[0x5F];
    short nEventSkill[3];                   // 0x118
    char unk0x11E[0x6];
    int dwEventSkillCalc[3];                // 0x124
};
struct D2DataTablesStrc
{
    char unk0x000[0x11B8];
    int nSkillCount;              // 0x11B8
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
struct Object_1401B5340;
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x000000014032BC80
struct D2InventoryGridStrc
{
    char unk0x00[0x18];
    D2UnitStrc** ppItems;                   // 0x18
};
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
};
struct GridInfo;
extern GridInfo g_GridInfo;   // 0x00000001418A6950
D2InventoryGridStrc* INVENTORY_GetGrid(D2InventoryStrc* pInventory, unsigned long long nIndex, const GridInfo* pInfo);   // 0x000000014023E110
// iblis: differs the same objects under the type names this unit uses
D2InventoryStrc* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
// iblis: differs the same objects under the type names this unit uses
int sub_000000014023D330(D2UnitStrc* pUnit);   // 0x000000014023D330
// iblis: differs the same object under the type this unit uses
bool sub_0000000140239C30(D2UnitStrc* pUnit);   // 0x0000000140239C30
bool sub_000000014023B140(D2UnitStrc* pUnit, bool bUsesClaws, D2UnitStrc* pRightHand, D2UnitStrc* pLeftHand, unsigned short nCheck, int nItemType);   // 0x000000014023B140
// iblis: differs the same object under the type this unit uses
int sub_000000014041F760(D2UnitStrc* pUnit, int nSkill, int nLevel, D2UnitStrc* pTarget, int nArg5);   // 0x000000014041F760
__forceinline unsigned int SEED_Roll(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = (unsigned long long)pSeed->nLowSeed * 0x6AC690C5 + (unsigned long long)pSeed->nHighSeed;
    pSeed->nHighSeed = *(unsigned int*)((char*)&nSeed + 4);
    pSeed->nLowSeed = *(unsigned int*)((char*)&nSeed + 0);
    return pSeed->nLowSeed;
}
__forceinline int SEED_RollLimited(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if (((unsigned int)nMax - 1) & nMax)
        return SEED_Roll(pSeed) % nMax;
    return SEED_Roll(pSeed) & (nMax - 1);
}
inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}
inline int UNITS_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 1;
    if (pUnit->nFlags & 0x10000)
        return 1;
    switch (pUnit->dwUnitType)
    {
    case 1:
    {
        int nMode = pUnit->mode;
        return nMode == 0 || nMode == 12;
    }
    case 0:
    {
        int nMode = pUnit->mode;
        return nMode == 0 || nMode == 17;
    }
    }
    if (pUnit->secondaryFlags & 0x4000000)
        return 1;
    return 0;
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}
inline void D2_Swap(D2UnitStrc*& pFirst, D2UnitStrc*& pSecond)
{
    D2UnitStrc* pSwap = pFirst;
    pFirst = pSecond;
    pSecond = pSwap;
}
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int SKILLS_EvaluateSkillFormula(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nLevel)
{
    return sub_000000014028D240(nVersion, (Object_1401B5340*)pUnit, nCalc, nSkillId, nLevel);
}
inline D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    while (pSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
            return pSkill;
        pSkill = pSkill->pNextSkill;
    }
    return nullptr;
}
inline D2UnitStrc* INVENTORY_GetItemFromBodyLoc(D2InventoryStrc* pInventory, int nBodyLoc)
{
    if (pInventory->dwSignature != 0x1020304)
        return nullptr;
    D2InventoryGridStrc* pGrid = INVENTORY_GetGrid(pInventory, 0, &g_GridInfo);
    if (!pGrid)
        return nullptr;
    return pGrid->ppItems[nBodyLoc];
}
inline bool UNITS_CheckHandItems(D2UnitStrc* pUnit, unsigned short nCheck, int nItemType)
{
    D2InventoryStrc* pInventory = sub_0000000140236970(pUnit);
    D2UnitStrc* pRightHand = pInventory ? INVENTORY_GetItemFromBodyLoc(pInventory, 5) : nullptr;
    D2UnitStrc* pLeftHand = pInventory ? INVENTORY_GetItemFromBodyLoc(pInventory, 4) : nullptr;
    const bool bBothHands = sub_000000014023D330(pUnit) && sub_0000000140239C30(pUnit);
    return sub_000000014023B140(pUnit, bBothHands, pRightHand, pLeftHand, nCheck, nItemType);
}

// Skill event: with the chance that the skill's record gives, has the unit (or the one that the event names) use the record's
// other skill on the target. A flag on the skill keeps it from setting itself off again.
// 0x000000014036B580
int sub_000000014036B580(D2GameStrc* pGame, int nEvent, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg5, int nSkillId, int nSkillLevel, int nArg8, D2UnitKeyStrc* pOwner)
{
    if (!pUnit || !pTarget)
        return 0;
    const int nSkill = nSkillId;
    int nLevel = nSkillLevel;
    Record_1401B7560* pSkillsTxt = sub_0000000140067390(pGame->nVersion, nSkill);
    if (!pSkillsTxt)
        return 0;
    if (SKILLS_EvaluateSkillFormula(pGame->nVersion, pUnit, pSkillsTxt->dwAuraCalc[2], nSkill, nLevel))
    {
        D2UnitStrc* pSwap = pUnit;
        pUnit = pTarget;
        pTarget = pSwap;
    }
    if (UNITS_GetUnitType(pTarget) != 0 && UNITS_GetUnitType(pTarget) != 1)
        return 0;
    if (pSkillsTxt->dwAuraCalc[3])
    {
        D2UnitStrc* pOwnerUnit = sub_000000014032BC80(pGame, pOwner->nUnitType, pOwner->nUnitGUID);
        pUnit = pOwnerUnit;
        if (UNITS_IsDead(pOwnerUnit))
            return 0;
    }
    D2SkillStrc* pSkill = SKILLS_GetSkillById(pUnit, nSkill, -1);
    if (!pSkill)
        return 0;
    if (pSkill->nFlags & 0x4000)
        return 0;
    const short nEventSkill = pSkillsTxt->nEventSkill[0];
    if (nEventSkill < 0 || nEventSkill >= DATATBLS_GetDataTables(pGame->nVersion)->nSkillCount)
        return 0;
    if (nLevel < 0)
        nLevel = 1;
    const int nChance = SKILLS_EvaluateSkillFormula(pGame->nVersion, pUnit, pSkillsTxt->dwAuraCalc[0], nSkill, nLevel);
    if (nChance < (int)SEED_RollLimited(&pUnit->pSeed, 100))
        return 0;
    if (SKILLS_EvaluateSkillFormula(pGame->nVersion, pUnit, pSkillsTxt->dwAuraCalc[1], nSkill, nLevel) > 0)
    {
        if (!UNITS_CheckHandItems(pUnit, pSkillsTxt->nItemCheck, pSkillsTxt->nItemType))
            return 0;
    }
    pSkill->nFlags |= 0x4000;
    const int nEventLevel = SKILLS_EvaluateSkillFormula(pGame->nVersion, pUnit, pSkillsTxt->dwEventSkillCalc[0], nSkill, nLevel);
    sub_000000014041F760(pUnit, nEventSkill, nEventLevel, pTarget, 0);
    pSkill->nFlags &= ~0x4000;
    return 1;
}
