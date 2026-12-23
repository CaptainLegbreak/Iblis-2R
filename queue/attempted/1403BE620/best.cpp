#include "D2Assert.h"

struct D2GameStrc;
struct D2ActiveRoomStrc;
struct Game;
struct D2UnitStrc;
struct D2AiControlStrc
{
    char unk0x00[0x38];
    unsigned short nAiFlags;                // 0x38
    char unk0x3A[0x26];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2MonsterDataStrc
{
    char unk0x00[0x38];
    D2AiControlStrc* pAiControl;            // 0x38
};
struct D2ItemLinkStrc
{
    char unk0x00[0x10];
    D2UnitStrc* pNextItem;                  // 0x10
};
struct D2ItemDataStrc
{
    char unk0x00[0xA0];
    D2ItemLinkStrc tExtraData;              // 0xA0
};
struct D2StatListExStrc
{
    char unk0x00[0x1C];
    unsigned int dwFlags;                   // 0x1C
    char unk0x20[0x58];
    D2StatListExStrc* pParent;              // 0x78
    char unk0x80[0x60];
    D2UnitStrc* pOwner;                     // 0xE0
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nStaticX;                           // 0x10
    int nStaticY;                           // 0x14
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x0
    int dwClassId;                          // 0x4
    int id;                                 // 0x8
    int mode;                               // 0xC
    union
    {
        D2MonsterDataStrc* pMonsterData;    // 0x10
        D2ItemDataStrc* pItemData;          // 0x10
    };
    char unk0x18[0x20];
    union
    {
        D2StaticPathStrc* pStaticPath;      // 0x38
        D2DynamicPathStrc* pDynamicPath;    // 0x38
    };
    char unk0x40[0x48];
    D2StatListExStrc* stats;                // 0x88
    char unk0x90[0x94];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x4];
    int nNode;                              // 0x130
    char unk0x134[0x89];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    char unk0x04[0xC];
    D2UnitStrc* pFirstItem;                 // 0x10
};
struct Unit;
Unit* sub_0000000140365500(Game*, Unit*, int, int);   // 0x0000000140365500
void sub_00000001403632B0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nUnitId, int bKill);   // 0x00000001403632B0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
struct Owner_14023CB20;
void sub_000000014023CB20(Owner_14023CB20* pRoom, int nUnitType, int nUnitId);   // 0x000000014023CB20
struct Game_14041B130;
void Remove(Game_14041B130* pGame, D2UnitStrc* pUnit);   // 0x00000001403757F0
void UNITS_ChangeAnimMode(Unit*, int);   // 0x000000014027F320
int sub_0000000140256210(Unit* unit);   // 0x0000000140256210
void sub_0000000140254410(Unit* p, int stat, int value, unsigned short layer);   // 0x0000000140254410
int PLAYERPETS_MarkPetAlive(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pPet);   // 0x0000000140363DA0
void sub_00000001404367B0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nState);   // 0x00000001404367B0
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
struct Unit_14027D6D0;
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
void sub_0000000140252850(unsigned char nVersion, void* pStatList);   // 0x0000000140252850
void sub_0000000140254D30(void* pOwner, Unit* stats, int bEnable);   // 0x0000000140254D30
void sub_00000001403649A0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nX, int nY);   // 0x00000001403649A0
void sub_000000014039E800(Game* pGame, Unit* pPlayer);   // 0x000000014039E800

inline Unit* AsUnit(D2UnitStrc* pUnit) { return reinterpret_cast<Unit*>(pUnit); }

inline int UNITS_GetY(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nStaticY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}
inline int UNITS_GetX(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nStaticX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}
inline D2AiControlStrc* AIGENERAL_GetAiControl(D2UnitStrc* pUnit)
{
    if (!pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pAiControl;
}
inline void AIGENERAL_SetOwnerData(D2GameStrc* pGame, D2UnitStrc* pUnit, int nOwnerGUID, int nOwnerType)
{
    if (pUnit->dwUnitType != 1)
        return;
    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControl(pUnit);
    pAiControl->dwOwnerGUIDEx = nOwnerGUID;
    pAiControl->nAiFlags &= 0xFFFC;
    pAiControl->dwOwnerTypeEx = nOwnerType;
    pAiControl->pGame = pGame;
}
inline void RemoveExistingPet(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2UnitStrc* pPet = reinterpret_cast<D2UnitStrc*>(sub_0000000140365500(reinterpret_cast<Game*>(pGame), AsUnit(pPlayer), 7, 0));
    if (!pPet)
        return;
    AIGENERAL_SetOwnerData(pGame, pPet, -1, 1);
    sub_00000001403632B0(pGame, pPlayer, pPet->id, 0);
    const int nPetId = pPet->id;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPet);
    sub_000000014023CB20(reinterpret_cast<Owner_14023CB20*>(pRoom), 1, nPetId);
    Remove(reinterpret_cast<Game_14041B130*>(pGame), pPet);
}
inline D2InventoryStrc* CheckInventory(void* p)
{
    D2InventoryStrc* pInventory = static_cast<D2InventoryStrc*>(p);
    return pInventory && pInventory->dwSignature == 0x1020304 ? pInventory : nullptr;
}
inline D2ItemLinkStrc* INVENTORY_GetLink(D2UnitStrc* pItem)
{
    return pItem && pItem->dwUnitType == 4 && pItem->pItemData ? &pItem->pItemData->tExtraData : nullptr;
}
inline D2UnitStrc* INVENTORY_GetNextItem(D2UnitStrc* pItem)
{
    D2ItemLinkStrc* pLink = INVENTORY_GetLink(pItem);
    return pLink ? pLink->pNextItem : nullptr;
}
inline void SUNITNPC_RelinkItemStatLists(D2UnitStrc* pUnit)
{
    D2InventoryStrc* pInventory = CheckInventory(sub_000000014027D6D0(reinterpret_cast<Unit_14027D6D0*>(pUnit)));
    if (!pInventory)
        return;
    D2UnitStrc* pNext;
    for (D2UnitStrc* pItem = pInventory->pFirstItem; pItem && pItem->dwUnitType == 4; pItem = pNext)
    {
        pNext = INVENTORY_GetNextItem(pItem);
        D2StatListExStrc* pStatList = pItem->stats;
        if (pStatList && pStatList->pParent && (pStatList->pParent->dwFlags & 0x80000000))
        {
            const int bEnable = !(pStatList->dwFlags & 0x40000000);
            if (pStatList->pParent->pOwner)
            {
                sub_0000000140252850(pItem->nItemsTxtVersion, pStatList);
                sub_0000000140254D30(pUnit, AsUnit(pItem), bEnable);
            }
        }
    }
}

// Brings a player's dead hireling back to life, in place of the one it has.
// 0x00000001403BE620
void SUNITNPC_ResurrectHireling(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pPet)
{
    if (!pPet || !pPlayer)
        return;
    RemoveExistingPet(pGame, pPlayer);
    UNITS_ChangeAnimMode(AsUnit(pPet), 1);
    sub_0000000140254410(AsUnit(pPet), 6, sub_0000000140256210(AsUnit(pPet)), 0);
    PLAYERPETS_MarkPetAlive(pGame, pPlayer, pPet);
    sub_00000001404367B0(pGame, pPet, nullptr, pPlayer->nNode);
    sub_000000014029D1C0(pPet, 1, 0);
    sub_000000014029D1C0(pPet, 107, 0);
    sub_000000014029D1C0(pPet, 154, 0);
    pPet->dwFlags |= 0x402000E;
    pPet->secondaryFlags &= ~0x40000;
    SUNITNPC_RelinkItemStatLists(pPet);
    sub_00000001403649A0(pGame, pPlayer, UNITS_GetX(pPlayer), UNITS_GetY(pPlayer));
    sub_000000014039E800(reinterpret_cast<Game*>(pGame), AsUnit(pPlayer));
}
