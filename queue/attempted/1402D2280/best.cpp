#include "D2Assert.h"

// After Iblis-Codex's ITEMMODE_RecalcEquippedItemStates (1.14d 0x0055DBC0, Source/D2Game/ITEMS/ItemMode.cpp), as D2R
// reworked it: every hand item is first taken off, then put back in two passes (the second may swap weapons), set
// items refreshed, unusable skills removed and the client told.

struct StatList;
struct StatRecord;
struct D2GameStrc;
struct Target_140313930;

struct StatListOwner_1402D2280
{
    char _unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    char _unk0x20[0xE0 - 0x20];
    void* pOwner;                           // 0xE0
};

struct StatList
{
    char _unk0x00[0x78];
    StatListOwner_1402D2280* pMyLastList;   // 0x78
};

struct D2ItemNodeStrc_1402D2280
{
    char _unk0x00[0x10];
    struct D2UnitStrc* pNextItem;           // 0x10
    char _unk0x18[0x19 - 0x18];
    unsigned char nPage;                    // 0x19
};

struct D2ItemDataStrc
{
    int dwQualityNo;                        // 0x00
    char _unk0x04[0x18 - 0x04];
    unsigned int dwItemFlags;               // 0x18
    char _unk0x1C[0xA0 - 0x1C];
    D2ItemNodeStrc_1402D2280 tNode;         // 0xA0
};

struct D2SkillsTxtId
{
    short nSkillId;                         // 0x00
};

struct D2SkillStrc
{
    D2SkillsTxtId* pSkillsTxt;              // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char _unk0x10[0x38 - 0x10];
    int nSkillFlags;                        // 0x38
};

struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
    D2SkillStrc* pLeftSkill;                // 0x08
    D2SkillStrc* pRightSkill;               // 0x10
    D2SkillStrc* pUsedSkill;                // 0x18
};

struct D2PlayerDataStrc
{
    char _unk0x00[0xF0];
    Target_140313930* pClient;              // 0xF0
};

struct D2PetOwnerStrc_1402D2280
{
    char _unk0x00[0x60];
    D2GameStrc* pGame;                      // 0x60
    int nOwnerGUID;                         // 0x68
    int nOwnerType;                         // 0x6C
};

struct D2MonsterDataStrc
{
    char _unk0x00[0x38];
    D2PetOwnerStrc_1402D2280* pOwnerInfo;   // 0x38
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x0C - 0x08];
    int dwAnimMode;                         // 0x0C
    union
    {
        D2ItemDataStrc* pItemData;          // 0x10
        D2PlayerDataStrc* pPlayerData;
        D2MonsterDataStrc* pMonsterData;
    };
    char _unk0x18[0x40 - 0x18];
    void* pAnimSeq;                         // 0x40
    char _unk0x48[0x58 - 0x48];
    int dwSeqMode;                          // 0x58
    char _unk0x5C[0x88 - 0x5C];
    StatList* stats;                        // 0x88
    char _unk0x90[0x100 - 0x90];
    D2SkillListStrc* pSkills;               // 0x100
    char _unk0x108[0x124 - 0x108];
    unsigned int dwFlags;                   // 0x124
    unsigned int dwFlagEx;                  // 0x128
    char _unk0x12C[0x1BD - 0x12C];
    unsigned char nDataSet;                 // 0x1BD
};

struct Inventory_1402D2280
{
    unsigned int signature;                 // 0x00
    char _unk0x04[0x10 - 0x04];
    D2UnitStrc* pFirstItem;                 // 0x10
};

struct Grid_1402D2280
{
    char _unk0x00[0x18];
    D2UnitStrc** slots;                     // 0x18
};

struct SkillEvent_1402D2280
{
    int nSkillId;                           // 0x00
    char _unk0x04[0x0C - 0x04];
    int nSkillState;                        // 0x0C
    int n10;                                // 0x10
};

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                 // 0x106
    char _unk0x107[0x19268 - 0x107];
    SkillEvent_1402D2280* pSkillEvents;     // 0x19268
    unsigned long long nSkillEvents;        // 0x19270
};

struct Vitals_1402D1C20
{
    int nLife;                              // 0x00
    int nMaxLife;                           // 0x04
    int nMana;                              // 0x08
    int nMaxMana;                           // 0x0C
    int nStamina;                           // 0x10
    int nMaxStamina;                        // 0x14
    int nRightSkillId;                      // 0x18
    int nLeftSkillId;                       // 0x1C
    int nRightValue;                        // 0x20
    int nLeftValue;                         // 0x24
    char _unk0x28[0x80 - 0x28];
    bool bRestored;                         // 0x80
};

struct GridInfo;
struct Info;
extern GridInfo g_GridInfo;   // 0x00000001418A6950

void sub_00000001402D1C20(D2UnitStrc* pUnit, Vitals_1402D1C20* pOut);   // 0x00000001402D1C20
void sub_00000001402D1E60(D2UnitStrc* pUnit, Vitals_1402D1C20* pState);   // 0x00000001402D1E60
void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
D2UnitStrc* sub_000000014023FBB0(Inventory_1402D2280* pInventory);   // 0x000000014023FBB0
Grid_1402D2280* INVENTORY_GetGrid(Inventory_1402D2280* pInventory, unsigned long long nIndex, const Info* pInfo);   // 0x000000014023E110
int sub_000000014022ED30(D2UnitStrc* pItem, D2UnitStrc* pUnit);   // 0x000000014022ED30
int sub_00000001402D2160(D2UnitStrc* pUnit, D2UnitStrc* pItem);   // 0x00000001402D2160
void sub_00000001402D1B50(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem);   // 0x00000001402D1B50
void sub_0000000140241A00(void* pInventory, D2UnitStrc* pItem);   // 0x0000000140241A00
void sub_00000001402CFF00(D2GameStrc* pGame, D2UnitStrc* pItem, D2UnitStrc* pUnit, int nMode, int nNewMode);   // 0x00000001402CFF00
int IsA(void* pItem, int nItemType);   // 0x000000014022CD00
int sub_0000000140242B60(D2UnitStrc* pUnit, D2UnitStrc* pWeapon, D2UnitStrc* pItem, int nBodyLoc, unsigned char nFlag);   // 0x0000000140242B60
void sub_00000001402CF510(unsigned char nVersion, D2UnitStrc* pItem, D2UnitStrc* pUnit, int bAdd);   // 0x00000001402CF510
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
int sub_0000000140366020(D2GameStrc* pGame, D2UnitStrc* pUnit, int nItemId, int nParam);   // 0x0000000140366020
void sub_0000000140248B10(D2UnitStrc* pUnit, int nSkillId, int bDecrement);   // 0x0000000140248B10
void sub_0000000140318D70(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140318D70
void sub_000000014037AF50(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill, int nSkillState);   // 0x000000014037AF50
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x000000014032BC80
void sub_00000001403125B0(Target_140313930* pTarget, D2UnitStrc* pUnit);   // 0x00000001403125B0

inline Inventory_1402D2280* UNITS_GetInventory(D2UnitStrc* pUnit)
{
    return (Inventory_1402D2280*)sub_0000000140236970(pUnit);
}

inline D2UnitStrc* INVENTORY_GetFirstItem(Inventory_1402D2280* pInventory)
{
    if (pInventory->signature != 0x1020304)
    {
        return nullptr;
    }
    return pInventory->pFirstItem;
}

inline D2ItemNodeStrc_1402D2280* ITEMS_GetNode(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4 || !pItem->pItemData)
    {
        return nullptr;
    }
    return &pItem->pItemData->tNode;
}

inline D2UnitStrc* INVENTORY_GetNextItem(D2UnitStrc* pItem)
{
    D2ItemNodeStrc_1402D2280* pNode = ITEMS_GetNode(pItem);
    if (!pNode)
    {
        return nullptr;
    }
    return pNode->pNextItem;
}

inline D2UnitStrc* INVENTORY_UnitIsItem(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4)
    {
        return nullptr;
    }
    return pItem;
}

inline unsigned char INVENTORY_GetItemNodePage(D2UnitStrc* pItem)
{
    D2ItemNodeStrc_1402D2280* pNode = ITEMS_GetNode(pItem);
    if (!pNode)
    {
        return 0;
    }
    return pNode->nPage;
}

inline void* STATLIST_GetOwner(D2UnitStrc* pUnit)
{
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
    {
        return nullptr;
    }
    StatListOwner_1402D2280* pList = pStatList->pMyLastList;
    if (!pList || pList->dwFlags >= 0)
    {
        return nullptr;
    }
    return pList->pOwner;
}

inline bool ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (pItem->dwUnitType != 4 || !pItem->pItemData)
    {
        return false;
    }
    return (pItem->pItemData->dwItemFlags & dwFlag) != 0;
}

inline void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int bSet)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
    {
        if (bSet)
        {
            pItem->pItemData->dwItemFlags |= dwFlag;
        }
        else
        {
            pItem->pItemData->dwItemFlags &= ~dwFlag;
        }
    }
}

inline D2UnitStrc* INVENTORY_GetItemFromBodyLoc(Inventory_1402D2280* pInventory, unsigned int nBodyLoc)
{
    if (pInventory->signature != 0x1020304 || nBodyLoc > 12)
    {
        return nullptr;
    }
    Grid_1402D2280* pGrid = INVENTORY_GetGrid(pInventory, 0, (const Info*)&g_GridInfo);
    if (!pGrid)
    {
        return nullptr;
    }
    return pGrid->slots[nBodyLoc];
}

inline int UNITS_GetAnimOrSeqMode(D2UnitStrc* pUnit)
{
    if ((unsigned int)pUnit->dwUnitType <= 1 && pUnit->pAnimSeq)
    {
        return pUnit->dwSeqMode;
    }
    return pUnit->dwAnimMode;
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
    {
        return 0;
    }
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nDataSet, nStatId);
    if (!pRecord)
    {
        return 0;
    }
    return sub_000000014020BB70(pStatList, (nStatId << 16) + nLayer, pRecord);
}

inline Target_140313930* SUNIT_GetClientOfPlayerOrOwner(D2UnitStrc* pUnit)
{
    D2UnitStrc* pPlayer;
    if (pUnit->dwUnitType == 0)
    {
        pPlayer = pUnit;
    }
    else
    {
        if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        {
            return nullptr;
        }
        D2PetOwnerStrc_1402D2280* pOwnerInfo = pUnit->pMonsterData->pOwnerInfo;
        if (!pOwnerInfo || !pOwnerInfo->pGame)
        {
            return nullptr;
        }
        pPlayer = sub_000000014032BC80(pOwnerInfo->pGame, pOwnerInfo->nOwnerType, pOwnerInfo->nOwnerGUID);
        if (!pPlayer || pPlayer->dwUnitType != 0)
        {
            return nullptr;
        }
    }
    return pPlayer->pPlayerData->pClient;
}

// 0x00000001402D2280
void ITEMMODE_RecalcEquippedItemStates(D2GameStrc* pGame, D2UnitStrc* pUnit, int bRefresh)
{
    if (!pUnit)
    {
        return;
    }

    if (pUnit->dwUnitType != 0 && !(pUnit->dwFlags & 0x200))
    {
        return;
    }

    Vitals_1402D1C20 tState;
    tState.bRestored = false;
    sub_00000001402D1C20(pUnit, &tState);
    D2UnitStrc* pMainWeapon = sub_000000014023FBB0(UNITS_GetInventory(pUnit));
    Inventory_1402D2280* pInventory = UNITS_GetInventory(pUnit);
    if (!pInventory)
    {
        return;
    }

    for (D2UnitStrc* pLink = INVENTORY_GetFirstItem(pInventory); pLink; pLink = INVENTORY_GetNextItem(pLink))
    {
        D2UnitStrc* pItem = INVENTORY_UnitIsItem(pLink);
        if (pItem && INVENTORY_GetItemNodePage(pLink) == 1 && sub_000000014022ED30(pItem, pUnit) && !STATLIST_GetOwner(pItem) && sub_00000001402D2160(pUnit, pItem))
        {
            ITEMS_SetItemFlag(pItem, 0x4000, 0);
            sub_00000001402D1B50(pGame, pUnit, pItem);
        }
    }

    for (unsigned long long i = 1; i < 11; ++i)
    {
        D2UnitStrc* pItem = INVENTORY_GetItemFromBodyLoc(pInventory, (unsigned int)i);
        if (!pItem)
        {
            continue;
        }

        if (ITEMS_CheckItemFlag(pItem, 0x100) && !STATLIST_GetOwner(pItem))
        {
            continue;
        }

        if (ITEMS_CheckItemFlag(pItem, 0x4000) && !STATLIST_GetOwner(pItem))
        {
            continue;
        }

        ITEMS_SetItemFlag(pItem, 0x4000, 1);
        pUnit->dwFlagEx |= 0x80000000;
        sub_0000000140241A00(UNITS_GetInventory(pUnit), pItem);
        const int nMode = UNITS_GetAnimOrSeqMode(pItem);
        if (nMode == 1)
        {
            sub_00000001402CFF00(pGame, pItem, pUnit, nMode, nMode);
        }
        pUnit->dwFlagEx &= ~0x80000000;
    }

    bool bSecondPass = false;
    do
    {
        int bChanged;
        do
        {
            bChanged = 0;
            for (int i = 1; i < 11; ++i)
            {
                D2UnitStrc* pItem = INVENTORY_GetItemFromBodyLoc(pInventory, i);
                if (!pItem)
                {
                    continue;
                }

                if (ITEMS_CheckItemFlag(pItem, 0x100))
                {
                    continue;
                }

                if (!ITEMS_CheckItemFlag(pItem, 0x4000) && STATLIST_GetOwner(pItem))
                {
                    continue;
                }

                if (!sub_00000001402D2160(pUnit, pItem))
                {
                    continue;
                }

                if (!bSecondPass && pMainWeapon && IsA(pItem, 0x2D) && (i == 4 || i == 5) && pItem != pMainWeapon)
                {
                    continue;
                }

                if (pMainWeapon && pItem != pMainWeapon && (i == 4 || i == 5) && !sub_0000000140242B60(pUnit, pMainWeapon, pItem, i, 0xFF))
                {
                    continue;
                }

                ITEMS_SetItemFlag(pItem, 0x4000, 0);
                pUnit->dwFlagEx |= 0x80000000;
                sub_00000001402D1B50(pGame, pUnit, pItem);
                pUnit->dwFlagEx &= ~0x80000000;
                bChanged = 1;
            }

            for (unsigned long long i = 1; i < 11; ++i)
            {
                D2UnitStrc* pItem = INVENTORY_GetItemFromBodyLoc(pInventory, (unsigned int)i);
                if (pItem && pItem->dwUnitType == 4 && pItem->pItemData && pItem->pItemData->dwQualityNo == 5
                    && !ITEMS_CheckItemFlag(pItem, 0x100) && !ITEMS_CheckItemFlag(pItem, 0x4000))
                {
                    pUnit->dwFlagEx |= 0x80000000;
                    sub_00000001402CFF00(pGame, pItem, pUnit, 1, 1);
                    sub_00000001402CF510(pGame->nDataSet, pItem, pUnit, 1);
                    pUnit->dwFlagEx &= ~0x80000000;
                }
            }
        }
        while (bChanged);
        bSecondPass = !bSecondPass;
    }
    while (bSecondPass);

    sub_00000001402D1E60(pUnit, &tState);

    D2SkillListStrc* pSkillList = pUnit->pSkills;
    if (pSkillList)
    {
        D2SkillStrc* pNext;
        for (D2SkillStrc* pSkill = pSkillList->pFirstSkill; pSkill; pSkill = pNext)
        {
            pNext = pSkill->pNextSkill;
            const int nSkillId = pSkill->pSkillsTxt->nSkillId;
            if (pSkill->nSkillFlags)
            {
                continue;
            }
            if (STATLIST_UnitGetStatValue(pUnit, 0x6B, (unsigned short)nSkillId))
            {
                continue;
            }
            if (STATLIST_UnitGetStatValue(pUnit, 0x61, (unsigned short)nSkillId))
            {
                continue;
            }
            if (pSkill == pSkillList->pUsedSkill)
            {
                sub_0000000140366020(pGame, pUnit, nSkillId, 0);
            }
            sub_0000000140248B10(pUnit, nSkillId, 1);
        }
    }

    sub_0000000140318D70(pGame, pUnit);
    for (SkillEvent_1402D2280* pEvent = pGame->pSkillEvents; pEvent != pGame->pSkillEvents + pGame->nSkillEvents; ++pEvent)
    {
        sub_000000014037AF50(pGame, pUnit, pEvent->nSkillId, pEvent->nSkillState);
    }
    pGame->nSkillEvents = 0;

    sub_0000000140262540(pUnit);
    pUnit->dwFlagEx |= 1;
    if (pUnit->dwUnitType == 0)
    {
        pUnit->dwFlagEx |= 2;
    }

    if (bRefresh)
    {
        Target_140313930* pClient = SUNIT_GetClientOfPlayerOrOwner(pUnit);
        if (pClient)
        {
            sub_00000001403125B0(pClient, pUnit);
        }
    }
}
