struct Inventory_1400AE710;

struct ItemData_1400AE710
{
    char _unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char _unk0x1C[0x38];
    unsigned char nBodyLoc;                 // 0x54
    char _unk0x55[0x4B];
    Inventory_1400AE710* pOwnerInventory;   // 0xA0
    char _unk0xA8[0x11];
    unsigned char nStorePage;               // 0xB9
};

struct Unit_1400AE710
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x8];
    int dwUnitId;                           // 0x0C
    ItemData_1400AE710* pItemData;          // 0x10
    char _unk0x18[0x70];
    void* pStatList;                        // 0x88
    char _unk0x90[0x12D];
    unsigned char nDataVersion;             // 0x1BD
};

#pragma pack(push, 1)
struct EquipPacket_1400AE710
{
    unsigned char nHeader;                  // 0x00
    unsigned char nOwnerType;               // 0x01
    int nOwnerId;                           // 0x02
    int nItemId;                            // 0x06
    unsigned int nAction;                   // 0x0A
    int bSet;                               // 0x0E
};
#pragma pack(pop)

Unit_1400AE710* sub_0000000140067470(int nUnitId, int nUnitType);   // 0x0000000140067470
void sub_00000001400A65D0(Unit_1400AE710* pUnit);   // 0x00000001400A65D0
void sub_00000001400A71A0(Unit_1400AE710* pUnit, Unit_1400AE710* pItem, int nAction, unsigned char nBodyLoc);   // 0x00000001400A71A0
void sub_00000001400A7280(Unit_1400AE710* pUnit);   // 0x00000001400A7280
void sub_00000001400CB3B0(Unit_1400AE710* pUnit, int nMode);   // 0x00000001400CB3B0
void sub_00000001400CB4A0(Unit_1400AE710* pUnit, unsigned char nBodyLoc);   // 0x00000001400CB4A0
void sub_000000014020D2B0(unsigned char nVersion, void* pStatList);   // 0x000000014020D2B0
unsigned int sub_000000014022EB70(Unit_1400AE710* pPlayer, Unit_1400AE710* pSetItem, int bCountThisItem);   // 0x000000014022EB70
Inventory_1400AE710* sub_0000000140236970(Unit_1400AE710* pUnit);   // 0x0000000140236970
unsigned char sub_000000014023CE30(Unit_1400AE710* pPlayer, Unit_1400AE710* pItem);   // 0x000000014023CE30
void sub_000000014023FBB0(Inventory_1400AE710* pInventory);   // 0x000000014023FBB0
void sub_0000000140241A00(Inventory_1400AE710* pInventory, Unit_1400AE710* pItem);   // 0x0000000140241A00
void sub_000000014028AB90(Unit_1400AE710* pItem, unsigned int nMask);   // 0x000000014028AB90
void sub_000000014028AE50(Unit_1400AE710* pPlayer, Unit_1400AE710* pItem, int bFlag);   // 0x000000014028AE50
int sub_000000014028B0E0(Unit_1400AE710* pPlayer, Unit_1400AE710* pItem, int bFlag, int bForce);   // 0x000000014028B0E0

static __forceinline Inventory_1400AE710** GetOwnerInventory_1400AE710(Unit_1400AE710* pItem)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return &pItem->pItemData->pOwnerInventory;
    return nullptr;
}

static __forceinline void SetItemFlag_1400AE710(Unit_1400AE710* pItem, unsigned int nFlag, int bSet)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
    {
        if (bSet)
            pItem->pItemData->dwItemFlags |= nFlag;
        else
            pItem->pItemData->dwItemFlags &= ~nFlag;
    }
}

// Handles an equip (0x100) or unequip (0x200) message: moves the item on or off its owner's body and refreshes
// the owner's inventory, stats, graphics and set bonuses.
// 0x00000001400AE710
void sub_00000001400AE710(EquipPacket_1400AE710* pPacket)
{
    Unit_1400AE710* pItem = sub_0000000140067470(pPacket->nItemId, 4);
    if (!pItem)
        return;
    Unit_1400AE710* pOwner = sub_0000000140067470(pPacket->nOwnerId, pPacket->nOwnerType);
    if (!pOwner)
        return;

    unsigned char nBodyLoc = sub_000000014023CE30(pOwner, pItem);
    if (pPacket->nAction == 0x100)
    {
        if (pItem->dwUnitType == 4 && pItem->pItemData && (pItem->pItemData->nBodyLoc == 4 || pItem->pItemData->nBodyLoc == 5))
            sub_00000001400A65D0(pOwner);
        SetItemFlag_1400AE710(pItem, pPacket->nAction, pPacket->bSet);
        if (Inventory_1400AE710* pInventory = sub_0000000140236970(pOwner))
        {
            sub_0000000140241A00(pInventory, pItem);
            if (pOwner->dwUnitType == 0)
                sub_000000014023FBB0(sub_0000000140236970(pOwner));
            if (pItem->pStatList)
                sub_000000014020D2B0(pItem->nDataVersion, pItem->pStatList);
            sub_00000001400CB4A0(pOwner, nBodyLoc);
        }
        sub_00000001400CB3B0(pOwner, 0);
        sub_000000014028B0E0(pOwner, pItem, 1, 1);
    }
    else if (pPacket->nAction == 0x200)
    {
        SetItemFlag_1400AE710(pItem, 0x100, 0);
        sub_00000001400A71A0(pOwner, pItem, 0, nBodyLoc);
        if (pItem->dwUnitType == 4)
        {
            Inventory_1400AE710* pInventory = sub_0000000140236970(pOwner);
            if (!pInventory)
                goto refresh;
            Inventory_1400AE710** ppOwner = GetOwnerInventory_1400AE710(pItem);
            unsigned int nMask = 0;
            if (ppOwner && pInventory == *ppOwner && pItem->pItemData->nStorePage == 3)
                nMask = sub_000000014022EB70(pOwner, pItem, 1);
            sub_000000014028AB90(pItem, nMask);
            sub_000000014028AE50(pOwner, pItem, 0);
        }
    }
    else
        return;
refresh:
    sub_00000001400A7280(pOwner);
}
