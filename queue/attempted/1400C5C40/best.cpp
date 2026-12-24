struct Inventory_1400C5C40;

struct ItemData_1400C5C40
{
    char _unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char _unk0x1C[0x38];
    unsigned char nBodyLoc;                 // 0x54
    char _unk0x55[0x4B];
    Inventory_1400C5C40* pOwnerInventory;   // 0xA0
    char _unk0xA8[0x11];
    unsigned char nStorePage;               // 0xB9
};

struct Unit_1400C5C40
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x8];
    int dwUnitId;                           // 0x0C
    ItemData_1400C5C40* pItemData;          // 0x10
    char _unk0x18[0x70];
    void* pStatList;                        // 0x88
    char _unk0x90[0x12D];
    unsigned char nDataVersion;             // 0x1BD
};

#pragma pack(push, 1)
struct EquipPacket_1400C5C40
{
    unsigned char nHeader;                  // 0x00
    unsigned char nOwnerType;               // 0x01
    int nOwnerId;                           // 0x02
    int nItemId;                            // 0x06
    unsigned int nAction;                   // 0x0A
    int bSet;                               // 0x0E
};
#pragma pack(pop)

Unit_1400C5C40* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void sub_00000001400BD550(Unit_1400C5C40* pUnit);   // 0x00000001400BD550
void sub_00000001400BE390(Unit_1400C5C40* pUnit, Unit_1400C5C40* pItem, int nAction, unsigned char nBodyLoc);   // 0x00000001400BE390
void sub_00000001400BE470(Unit_1400C5C40* pUnit);   // 0x00000001400BE470
void sub_00000001400E2A20(Unit_1400C5C40* pUnit, int nMode);   // 0x00000001400E2A20
void sub_00000001400E2B10(Unit_1400C5C40* pUnit, unsigned char nBodyLoc);   // 0x00000001400E2B10
void sub_0000000140252850(unsigned char nVersion, void* pStatList);   // 0x0000000140252850
unsigned int sub_0000000140275840(Unit_1400C5C40* pPlayer, Unit_1400C5C40* pSetItem, int bCountThisItem);   // 0x0000000140275840
Inventory_1400C5C40* sub_000000014027D6D0(Unit_1400C5C40* pUnit);   // 0x000000014027D6D0
unsigned char sub_0000000140283DD0(Unit_1400C5C40* pPlayer, Unit_1400C5C40* pItem);   // 0x0000000140283DD0
void sub_0000000140286B70(Inventory_1400C5C40* pInventory);   // 0x0000000140286B70
void sub_0000000140288930(Inventory_1400C5C40* pInventory, Unit_1400C5C40* pItem);   // 0x0000000140288930
void sub_00000001402D43D0(Unit_1400C5C40* pItem, unsigned int nMask);   // 0x00000001402D43D0
void sub_00000001402D4690(Unit_1400C5C40* pPlayer, Unit_1400C5C40* pItem, int bFlag);   // 0x00000001402D4690
int sub_00000001402D4920(Unit_1400C5C40* pPlayer, Unit_1400C5C40* pItem, int bFlag, int bForce);   // 0x00000001402D4920

static __forceinline Inventory_1400C5C40** GetOwnerInventory_1400C5C40(Unit_1400C5C40* pItem)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return &pItem->pItemData->pOwnerInventory;
    return nullptr;
}

static __forceinline void SetItemFlag_1400C5C40(Unit_1400C5C40* pItem, unsigned int nFlag, int bSet)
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
// 0x00000001400C5C40
void sub_00000001400C5C40(EquipPacket_1400C5C40* pPacket)
{
    Unit_1400C5C40* pItem = sub_000000014006DD30(pPacket->nItemId, 4);
    if (!pItem)
        return;
    Unit_1400C5C40* pOwner = sub_000000014006DD30(pPacket->nOwnerId, pPacket->nOwnerType);
    if (!pOwner)
        return;

    unsigned char nBodyLoc = sub_0000000140283DD0(pOwner, pItem);
    if (pPacket->nAction == 0x100)
    {
        if (pItem->dwUnitType == 4 && pItem->pItemData && (pItem->pItemData->nBodyLoc == 4 || pItem->pItemData->nBodyLoc == 5))
            sub_00000001400BD550(pOwner);
        SetItemFlag_1400C5C40(pItem, pPacket->nAction, pPacket->bSet);
        if (Inventory_1400C5C40* pInventory = sub_000000014027D6D0(pOwner))
        {
            sub_0000000140288930(pInventory, pItem);
            if (pOwner->dwUnitType == 0)
                sub_0000000140286B70(sub_000000014027D6D0(pOwner));
            if (pItem->pStatList)
                sub_0000000140252850(pItem->nDataVersion, pItem->pStatList);
            sub_00000001400E2B10(pOwner, nBodyLoc);
        }
        sub_00000001400E2A20(pOwner, 0);
        sub_00000001402D4920(pOwner, pItem, 1, 1);
    }
    else if (pPacket->nAction == 0x200)
    {
        SetItemFlag_1400C5C40(pItem, 0x100, 0);
        sub_00000001400BE390(pOwner, pItem, 0, nBodyLoc);
        if (pItem->dwUnitType == 4)
        {
            Inventory_1400C5C40* pInventory = sub_000000014027D6D0(pOwner);
            if (!pInventory)
                goto refresh;
            Inventory_1400C5C40** ppOwner = GetOwnerInventory_1400C5C40(pItem);
            unsigned int nMask = 0;
            if (ppOwner && pInventory == *ppOwner && pItem->pItemData->nStorePage == 3)
                nMask = sub_0000000140275840(pOwner, pItem, 1);
            sub_00000001402D43D0(pItem, nMask);
            sub_00000001402D4690(pOwner, pItem, 0);
        }
    }
    else
        return;
refresh:
    sub_00000001400BE470(pOwner);
}
