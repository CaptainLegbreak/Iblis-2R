#include "D2Assert.h"

struct Unit;
struct D2GameStrc;
struct Record_140214DE0;
struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x48 - 0x1C];
    unsigned short aPrefixes[3];            // 0x48
    unsigned short aSuffixes[3];            // 0x4E
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x10 - 0x08];
    D2ItemDataStrc* pItemData;              // 0x010
    char unk0x018[0x1BD - 0x18];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct ItemDrop_1402DF330
{
    char unk0x00[0xA8];
    int nPrefix;                            // 0xA8: the prefix the item is to get
    int aPrefixRest[2];                     // 0xAC
    int nSuffix;                            // 0xB4: the suffix the item is to get
};

unsigned short sub_000000014022EFB0(Unit* pItem);   // 0x000000014022EFB0
unsigned short ITEMS_RollMagicAffixesOld(Unit* pItem, int nFlag, int nA, int nB, int nC, int nD);   // 0x000000014037F0D0
// iblis: differs the result is used as a 16-bit value here (the caller zero-extends ax), so it is declared to return one
unsigned short ITEMS_RollMagicAffixesNew(Unit* pItem, int nFlag, int nA, int nB, int nC, int nD, int nE);   // 0x000000014037F460
// iblis: differs the result is used as a 16-bit value here (the caller zero-extends ax), so it is declared to return one
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0

inline unsigned short ITEMS_RollMagicAffixes(D2UnitStrc* pItem, int nFlag, int bForced, int nB, int bPrefix, int nAffix)
{
    if (sub_000000014022EFB0(reinterpret_cast<Unit*>(pItem)) >= 1)
        return ITEMS_RollMagicAffixesNew(reinterpret_cast<Unit*>(pItem), nFlag, bForced, nB, bPrefix, nAffix, 0);
    return ITEMS_RollMagicAffixesOld(reinterpret_cast<Unit*>(pItem), nFlag, bForced, nB, bPrefix, nAffix);
}
inline D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return nullptr;
    return pItem->pItemData;
}
inline void ITEMS_AssignPrefix(D2UnitStrc* pItem, unsigned short nPrefix, int nIndex)
{
    D2ItemDataStrc* pItemData = ITEMS_GetItemData(pItem);
    if (pItemData)
        pItemData->aPrefixes[nIndex] = nPrefix;
}
inline void ITEMS_AssignSuffix(D2UnitStrc* pItem, unsigned short nSuffix, int nIndex)
{
    D2ItemDataStrc* pItemData = ITEMS_GetItemData(pItem);
    if (pItemData)
        pItemData->aSuffixes[nIndex] = nSuffix;
}
inline void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int bSet)
{
    D2ItemDataStrc* pItemData = ITEMS_GetItemData(pItem);
    if (!pItemData)
        return;
    if (bSet)
        pItemData->dwItemFlags |= dwFlag;
    else
        pItemData->dwItemFlags &= ~dwFlag;
}

// Gives a magic item its prefix and suffix, the wanted ones or rolled ones.
// 0x00000001402DF330
int sub_00000001402DF330(D2GameStrc* pGame, D2UnitStrc* pItem, ItemDrop_1402DF330* pItemDrop)
{
    int bForced = 0;
    unsigned short nFirst = 0;
    unsigned short nSecond = 0;
    if (pItemDrop->nPrefix > 0)
    {
        nFirst = ITEMS_RollMagicAffixes(pItem, 1, 1, 1, 1, pItemDrop->nPrefix);
        ITEMS_AssignPrefix(pItem, nFirst, 0);
    }
    else if (pItemDrop->nSuffix <= 0)
    {
        nSecond = ITEMS_RollMagicAffixes(pItem, 1, 0, 1, 1, pItemDrop->nSuffix);
        ITEMS_AssignPrefix(pItem, nSecond, 0);
        if (!nSecond)
            bForced = 1;
    }
    if (pItemDrop->nSuffix > 0)
    {
        nSecond = ITEMS_RollMagicAffixes(pItem, 1, 1, 1, 0, pItemDrop->nSuffix);
        ITEMS_AssignSuffix(pItem, nSecond, 0);
    }
    else if (pItemDrop->nPrefix <= 0)
    {
        nFirst = ITEMS_RollMagicAffixes(pItem, 1, bForced, 1, 0, pItemDrop->nPrefix);
        ITEMS_AssignSuffix(pItem, nFirst, 0);
    }
    if (!nFirst && !nSecond)
    {
        D2_ASSERT(pItem);
        D2_ASSERT(pItem->dwUnitType == 4);
        Record_140214DE0* pItemsTxtRecord = sub_0000000140214DE0(pItem->nItemsTxtVersion, pItem->dwClassId);
        D2_ASSERT(pItemsTxtRecord);
        D2_ASSERT(false);
    }
    ITEMS_SetItemFlag(pItem, 0x10, 0);
    return 1;
}
