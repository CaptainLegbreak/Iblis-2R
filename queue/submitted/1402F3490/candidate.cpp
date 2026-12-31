#include "D2Assert.h"

struct D2GameStrc;
struct D2SkillsTxt_1402F3250
{
    short nSkillId;                         // 0x00
    char p02[0x25];
    unsigned char nFlags27;                 // 0x27
};
struct D2SkillStrc_1402F3250
{
    D2SkillsTxt_1402F3250* pSkillsTxt;      // 0x00
    D2SkillStrc_1402F3250* pNextSkill;      // 0x08
    int nMode;                              // 0x10
    char p14[0x38];
    int nOwnerGUID;                         // 0x4C
};
struct D2SkillListStrc_1402F3250
{
    D2SkillStrc_1402F3250* pFirstSkill;     // 0x00
    D2SkillStrc_1402F3250* pLeftSkill;      // 0x08
    D2SkillStrc_1402F3250* pRightSkill;     // 0x10
};
struct Target_140313930
{
    int nId;                                // 0x00
    int nState;                             // 0x04
};
struct D2PlayerDataStrc_1402F3250
{
    char p00[0xF0];
    Target_140313930* pClient;              // 0xF0
};
struct D2StatListExStrc_1402F3250
{
    char p00[0x1C];
    int dwFlags;                            // 0x1C
    char p20[0xAD0];
    unsigned int aStates[8];                // 0xAF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                          // 0x00C
    D2PlayerDataStrc_1402F3250* pPlayerData;  // 0x010
    char p018[0x70];
    D2StatListExStrc_1402F3250* stats;  // 0x088
    char p090[0x20];
    unsigned char nField0xB0;                    // 0x0B0
    char p0B1[0x37];
    int nOwnerType;                        // 0x0E8
    int nOwnerId;                        // 0x0EC
    char p0F0[0x10];
    D2SkillListStrc_1402F3250* pSkills;     // 0x100
    char p108[0x20];
    int secondaryFlags;                     // 0x128
    char p12C[0x91];
    unsigned char nVersion;                 // 0x1BD
};
struct D2InventoryStrc_1402F3250
{
    int dwSignature;                        // 0x00
    char p04[0x3C];
    D2UnitStrc* pCursorItem;                // 0x40
};
struct D2ActiveRoomStrc;

void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
int SKILLS_GetUseState(D2UnitStrc* pUnit, D2SkillStrc_1402F3250* pSkill);   // 0x000000014024AB50
// iblis: differs the same object under the type this unit uses
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}
inline D2UnitStrc* INVENTORY_GetCursorItem(D2InventoryStrc_1402F3250* pInventory)
{
    if (!pInventory)
        return nullptr;
    if (pInventory->dwSignature != 0x1020304)
        return nullptr;
    return pInventory->pCursorItem;
}
inline Target_140313930* SUNIT_GetClientFromPlayer(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 0)
        return nullptr;
    return pUnit->pPlayerData->pClient;
}
inline D2SkillStrc_1402F3250* SKILLLIST_GetSkill(D2SkillListStrc_1402F3250* pSkills, int nSkillId, int nOwnerGUID)
{
    if (!pSkills)
        return nullptr;
    D2SkillStrc_1402F3250* pSkill = pSkills->pFirstSkill;
    if (!pSkill)
        return nullptr;
    while (pSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
            return pSkill;
        pSkill = pSkill->pNextSkill;
    }
    return nullptr;
}
inline int SKILLS_GetSkillMode(D2SkillStrc_1402F3250* pSkill)
{
    if (!pSkill)
        return 0;
    return pSkill->nMode;
}
inline D2SkillsTxt_1402F3250* SKILLS_GetSkillsTxt(D2SkillStrc_1402F3250* pSkill)
{
    if (!pSkill)
        return nullptr;
    return pSkill->pSkillsTxt;
}
inline int SKILLS_StoreSkillMode(D2SkillStrc_1402F3250* pSkill, int* pMode)
{
    if (!pSkill)
    {
        *pMode = 0;
        return 0;
    }
    *pMode = pSkill->nMode;
    return *pMode;
}
inline int SKILLS_IsRestrictedState(int nState)
{
    switch (nState)
    {
    case 1:
    case 2:
    case 4:
        return 1;
    }
    return 0;
}
inline void SKILLS_GetSkillMode2(D2SkillStrc_1402F3250* pSkill, int* pMode)
{
    if (pSkill)
        *pMode = pSkill->nMode;
    else
        *pMode = 0;
}
// Whether a player's hands are free to use a skill, and the unit is alive.
inline int UNITS_CanUseSkill(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 0)
    {
        if (pUnit->nField0xB0)
            return 0;
        if (INVENTORY_GetCursorItem(static_cast<D2InventoryStrc_1402F3250*>(sub_0000000140236970(pUnit))))
            return 0;
    }
    if (pUnit->mode == 0 || pUnit->mode == 17)
        return 0;
    return 1;
}
// The client is in the game, the unit in a room, and a skill that has to be on one of the hands is there.
inline int PLAYER_IsReady(D2UnitStrc* pUnit, D2SkillStrc_1402F3250* const* ppSkill, const int* pOnHand)
{
    Target_140313930* pClient = SUNIT_GetClientFromPlayer(pUnit);
    if (!pClient || pClient->nState != 4)
        return 0;
    if (!UNITS_GetRoom(pUnit))
        return 0;
    if (*pOnHand && pUnit->pSkills->pLeftSkill != *ppSkill && pUnit->pSkills->pRightSkill != *ppSkill)
        return 0;
    return 1;
}
struct D2DataTablesStrc
{
    char p000[0x298];
    int nStatesTxtRecordCount;              // 0x298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* p08;                              // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
int sub_00000001402F2270(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nFirst, int nSecond, int nDistance);   // 0x00000001402F2270
// iblis: differs the same object under the type this unit uses
int sub_00000001402D4C00(D2GameStrc* pGame, int nGUID);   // 0x00000001402D4C00
// iblis: differs the same object under the type this unit uses

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int STATLIST_CheckState(D2StatListExStrc_1402F3250* pStatList, int nState)
{
    if (!pStatList)
        return 0;
    if (pStatList->dwFlags >= 0)
        return 0;
    return pStatList->aStates[nState >> 5] & (1 << (nState & 31));
}
inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
    case 1:
    case 3:
        if (nState >= DATATBLS_GetDataTables(pUnit->nVersion)->nStatesTxtRecordCount)
            return 0;
        return STATLIST_CheckState(pUnit->stats, nState);
    }
    return 0;
}
inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}

// Checks whether a player's skill can be used on a unit: 0 yes, 1 not now, 2 the skill can't be used.
// 0x00000001402F3490
int sub_00000001402F3490(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc_1402F3250** ppSkill, int* pTargetGUID, int* pTargetType, int nUnused, int* pMode, int* pOnHand)
{
    if (!pUnit || !*ppSkill)
        return 1;
    if (!UNITS_CanUseSkill(pUnit))
        return 1;
    D2UnitStrc* pTarget = sub_000000014032BC80(pGame, *pTargetType, *pTargetGUID);
    if (pTarget && STATES_CheckState(pTarget, 0x8F))
    {
        D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pTarget);
        if (pOwner)
        {
            *pTargetType = pOwner->dwUnitType;
            *pTargetGUID = pOwner->id;
        }
    }
    if ((unsigned int)*pTargetType >= 6)
        return 2;
    const int nResult = sub_00000001402F2270(pGame, pUnit, *pTargetType, *pTargetGUID, 50);
    if (nResult)
        return nResult;
    int nState = SKILLS_GetUseState(pUnit, *ppSkill);
    D2SkillsTxt_1402F3250* pSkillsTxt = SKILLS_GetSkillsTxt(*ppSkill);
    if (!pSkillsTxt)
        return 2;
    if (SKILLS_IsRestrictedState(nState))
    {
        if (pSkillsTxt->nFlags27 & 0x10)
        {
            *ppSkill = SKILLLIST_GetSkill(pUnit->pSkills, 0, -1);
            nState = SKILLS_GetUseState(pUnit, *ppSkill);
            *pOnHand = 0;
        }
    }
    if (nState)
        return 2;
    int nMode;
    if (*ppSkill)
        nMode = (*ppSkill)->nMode;
    else
        nMode = 0;
    *pMode = nMode;
    if (nMode == 0)
        return 2;
    if (!(pSkillsTxt->nFlags27 & 8))
    {
        switch (*pTargetType)
        {
        case 0:
        case 1:
        case 3:
            break;
        default:
            return 2;
        }
    }
    if (*pTargetType == 4 && sub_00000001402D4C00(pGame, *pTargetGUID))
        return 1;
    if (!PLAYER_IsReady(pUnit, ppSkill, pOnHand))
        return 1;
    return 0;
}
