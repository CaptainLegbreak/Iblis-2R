#include "D2Assert.h"
#include <cstring>

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x1BD - 0x8];
    uint8_t nVersion;                       // 0x1BD
};

struct Record_140214DE0
{
    char unk0x000[0x12B];
    uint8_t n2Handed;                       // 0x12B
    char unk0x12C[0x1C0 - 0x12C];
};

struct D2ItemModeArgStrc
{
    int bIsBow;                             // 0x00
    int bIsCrossBow;                        // 0x04
    int bIsBowQuiver;                       // 0x08
    int bIsCrossBowQuiver;                  // 0x0C
    int bIsShield;                          // 0x10
    int bIsWeapon;                          // 0x14
    int bIsTwoHanded;                       // 0x18
    int bCanUse2Weapons;                    // 0x1C
    int bIsThrowable;                       // 0x20
    int bIsRing;                            // 0x24
};

int IsA(void* pItem, int nItemType);   // 0x000000014022CD00
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0
int sub_0000000140228C10(D2UnitStrc* pItem);   // 0x0000000140228C10
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer);   // 0x000000014020E7C0

inline int ITEMS_CheckWeaponIfTwoHanded(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4)
        return 0;
    Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->nVersion, pItem->dwClassId);
    D2_ASSERT(pRecord);
    return pRecord->n2Handed != 0;
}

// ITEMMODE_BuildEquipmentTraits (Iblis-Codex): what an item is, and whether the unit can hold a weapon in each hand.
// 0x0000000140235C00
void sub_0000000140235C00(D2UnitStrc* pUnit, D2UnitStrc* pItem, D2ItemModeArgStrc* pArg)
{
    D2_ASSERT(pItem);
    D2_ASSERT(pUnit);
    memset(pArg, 0, sizeof(*pArg));
    if (pUnit->dwUnitType == 0 && (pUnit->dwClassId == 4 || (pUnit->dwClassId == 6 && IsA(pItem, 0x44))))
        pArg->bCanUse2Weapons = 1;
    if (IsA(pItem, 0x1B))
        pArg->bIsBow = 1;
    if (IsA(pItem, 0x23))
        pArg->bIsCrossBow = 1;
    if (IsA(pItem, 5))
        pArg->bIsBowQuiver = 1;
    if (IsA(pItem, 6))
        pArg->bIsCrossBowQuiver = 1;
    if (IsA(pItem, 0x33))
        pArg->bIsShield = 1;
    if (ITEMS_CheckWeaponIfTwoHanded(pItem))
        pArg->bIsTwoHanded = 1;
    if (IsA(pItem, 0x2D))
        pArg->bIsWeapon = 1;
    if (sub_0000000140228C10(pItem) || STATLIST_UnitGetItemStatOrSkillStatValue(pItem, 0x7D, 0))
        pArg->bIsThrowable = 1;
    if (IsA(pItem, 10))
        pArg->bIsRing = 1;
}
