// SCMD_HandleStatChange
// After Iblis-Codex's SCMD_HandleStatChange (1.14d 0x0045D4B0, Source/D2Client/GAME/SCmd.cpp): reacts to a stat the
// server changed on a unit: refreshes its equipment, and for the player relinks the items' stats and the active skills.
#include "D2Assert.h"

struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
};

struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    char _unk0x08[0x44 - 0x08];
    int nOwnerGUID;                         // 0x44
};

struct D2SkillListStrc
{
    char _unk0x00[0x08];
    D2SkillStrc* pLeftSkill;                // 0x08
    D2SkillStrc* pRightSkill;               // 0x10
};

struct D2UnitStrc;

struct D2StatListStrc
{
    char _unk0x00[0x1C];
    unsigned int dwFlags;                   // 0x1C
    char _unk0x20[0x78 - 0x20];
    D2StatListStrc* pParent;                // 0x78
    char _unk0x80[0xE0 - 0x80];
    D2UnitStrc* pOwner;                     // 0xE0
};

struct D2ItemExtraDataStrc
{
    char _unk0x00[0x10];
    D2UnitStrc* pNextItem;                  // 0x10
};

struct D2ItemDataStrc
{
    char _unk0x00[0xA0];
    D2ItemExtraDataStrc tExtraData;         // 0xA0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x08 - 0x04];
    int dwUnitId;                           // 0x08
    unsigned int mode;                      // 0x0C
    D2ItemDataStrc* pItemData;              // 0x10
    char _unk0x18[0x88 - 0x18];
    D2StatListStrc* stats;                  // 0x88
    char _unk0x90[0x100 - 0x90];
    D2SkillListStrc* pSkills;               // 0x100
    char _unk0x108[0x124 - 0x108];
    unsigned int dwFlagEx;                  // 0x124
    char _unk0x128[0x1BD - 0x128];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    char _unk0x04[0x10 - 0x04];
    D2UnitStrc* pFirstItem;                 // 0x10
};

extern int g_PlayerIndex;   // 0x0000000141EBE5EC

D2UnitStrc* sub_0000000140073B10(int nUnitId);   // 0x0000000140073B10
D2UnitStrc* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void sub_00000001400BE470(D2UnitStrc* pUnit);   // 0x00000001400BE470
D2InventoryStrc* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140252850(unsigned char nVersion, D2StatListStrc* pStatList);   // 0x0000000140252850
// iblis: differs the same object, seen through the types this unit names
void STATLIST_MergeStatLists(D2UnitStrc* pTarget, D2UnitStrc* pUnit, int bType);   // 0x0000000140254D30
void sub_0000000140290290(D2UnitStrc* pUnit, int nId, int nValue);   // 0x0000000140290290
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140290350(D2UnitStrc* pUnit, int nId, int nValue);   // 0x0000000140290350
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140075CF0(D2UnitStrc* pUnit, int nUnused);   // 0x0000000140075CF0
void sub_00000001400E2A20(D2UnitStrc* pUnit);   // 0x00000001400E2A20
// iblis: differs the mode argument is never passed here
void sub_00000001400CD890(D2UnitStrc* pUnit, int nValue);   // 0x00000001400CD890
void sub_0000000140143330(D2UnitStrc* pUnit, int nValue, int nExtra);   // 0x0000000140143330
void sub_0000000140076350(D2UnitStrc* pUnit);   // 0x0000000140076350

inline D2UnitStrc* CUNIT_GetPlayerUnit()
{
    return sub_0000000140073B10(g_PlayerIndex);
}

inline void SCMD_RefreshUnitItems(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return;
    D2UnitStrc* pClientUnit = sub_000000014006DD30(pUnit->dwUnitId, (unsigned char)pUnit->dwUnitType);
    if (pClientUnit)
        sub_00000001400BE470(pClientUnit);
}

inline int SKILLS_GetSkillIdFromSkill(D2SkillStrc* pSkill)
{
    if (!pSkill)
        return 0;
    return pSkill->pSkillsTxt->nSkillId;
}

inline int SKILLS_GetOwnerGUIDFromSkill(D2SkillStrc* pSkill)
{
    if (!pSkill)
        return -1;
    return pSkill->nOwnerGUID;
}

inline D2UnitStrc* INVENTORY_GetFirstItem(D2InventoryStrc* pInventory)
{
    if (pInventory->dwSignature != 0x1020304)
        return nullptr;
    return pInventory->pFirstItem;
}

inline D2UnitStrc* INVENTORY_GetNextItem(D2UnitStrc* pItem)
{
    if (D2ItemDataStrc* pItemData = pItem->pItemData)
    {
        if (D2ItemExtraDataStrc* pExtraData = &pItemData->tExtraData)
            return pExtraData->pNextItem;
    }
    return nullptr;
}

inline D2UnitStrc* STATLIST_GetOwner(D2UnitStrc* pUnit, int* pStatNotDynamic)
{
    D2StatListStrc* pStatListEx = pUnit->stats;
    if (!pStatListEx)
    {
        *pStatNotDynamic = 0;
        return nullptr;
    }

    D2StatListStrc* pParent = pStatListEx->pParent;
    if (!pParent)
    {
        *pStatNotDynamic = 0;
        return nullptr;
    }

    if (!(pParent->dwFlags & 0x80000000))
    {
        *pStatNotDynamic = 0;
        return nullptr;
    }

    *pStatNotDynamic = !(pStatListEx->dwFlags & 0x40000000);
    return pParent->pOwner;
}

inline void STATLIST_ExpireUnitStatlist(D2UnitStrc* pUnit)
{
    if (pUnit->stats)
        sub_0000000140252850(pUnit->nDataSet, pUnit->stats);
}

inline void AUTOMAP_RefreshItemStats(D2UnitStrc* pUnit)
{
    D2InventoryStrc* pInventory = sub_000000014027D6D0(pUnit);
    if (!pInventory)
        return;

    D2SkillListStrc* pSkills = pUnit->pSkills;
    int nLeftSkillId;
    int nLeftOwner;
    if (D2SkillStrc* pLeftSkill = pSkills->pLeftSkill)
    {
        nLeftSkillId = pLeftSkill->pSkillsTxt->nSkillId;
        nLeftOwner = pLeftSkill->nOwnerGUID;
    }
    else
    {
        nLeftSkillId = 0;
        nLeftOwner = -1;
    }
    int nRightSkillId;
    int nRightOwner;
    if (D2SkillStrc* pRightSkill = pSkills->pRightSkill)
    {
        nRightSkillId = pRightSkill->pSkillsTxt->nSkillId;
        nRightOwner = pRightSkill->nOwnerGUID;
    }
    else
    {
        nRightSkillId = 0;
        nRightOwner = -1;
    }

    for (D2UnitStrc* pItem = INVENTORY_GetFirstItem(pInventory); pItem; )
    {
        if (pItem->dwUnitType != 4)
            break;
        D2UnitStrc* pNext = INVENTORY_GetNextItem(pItem);
        int bStatNotDynamic = 0;
        if (STATLIST_GetOwner(pItem, &bStatNotDynamic))
        {
            STATLIST_ExpireUnitStatlist(pItem);
            STATLIST_MergeStatLists(pUnit, pItem, bStatNotDynamic);
        }
        pItem = pNext;
    }

    sub_0000000140290290(pUnit, nLeftSkillId, nLeftOwner);
    sub_0000000140290350(pUnit, nRightSkillId, nRightOwner);
}

inline void UNITMODE_SetUnitMode(D2UnitStrc* pUnit, int nMode)
{
    pUnit->dwFlagEx &= ~0x40u;
    if (sub_0000000140075CF0(pUnit, nMode))
    {
        sub_00000001400E2A20(pUnit);
        sub_00000001400CD890(pUnit, nMode);
        sub_0000000140143330(pUnit, nMode, 0);
    }
}

// 0x00000001400FC660
void SCMD_HandleStatChange(D2UnitStrc* pUnit, int nStat, int nValue)
{
    if (!pUnit)
        return;

    switch (nStat)
    {
    case 6:
        if (nValue && pUnit->mode == 0x11)
        {
            UNITMODE_SetUnitMode(pUnit, 5);
            sub_0000000140076350(pUnit);
        }
        break;

    case 0xC:
        SCMD_RefreshUnitItems(CUNIT_GetPlayerUnit());
        if (pUnit != CUNIT_GetPlayerUnit())
            break;
        AUTOMAP_RefreshItemStats(pUnit);

    case 0:
    case 2:
        sub_00000001400BE470(pUnit);
        break;
    }
}
