#include "D2Assert.h"
struct Settings_077F30
{
    char pad00[0x5C];
    unsigned char n5C;              // 0x5C
};
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688

struct ItemData_1401697D0 { char pad00[0x18]; unsigned int dwFlags; };
struct Unit_1401697D0
{
    int nType;                              // 0x000
    int nClassId;                           // 0x004
    char pad008[0x10 - 0x08];
    ItemData_1401697D0* pItemData;          // 0x010
    char pad018[0x124 - 0x18];
    unsigned int dwFlags;                   // 0x124
    char pad128[0x1BD - 0x128];
    unsigned char nVersion;                 // 0x1BD
};
struct Record_14025BCE0 { char pad000[0x12B]; unsigned char bClassSpecific; char pad12C[2]; short wType; };
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
// iblis: differs only the class flag at 0x12B and the type at 0x12E are read here
struct ItemTypeRecord { char pad00[0x20]; unsigned char nEquiv; };
ItemTypeRecord* sub_000000014026DAD0(unsigned char nVersion, int nId);   // 0x000000014026DAD0
// iblis: differs only the byte at 0x20 is read here
struct Record_1402B5C00 { char pad00[0x8C]; signed char nValue; };
Record_1402B5C00* sub_00000001402B5C00(unsigned char nVersion, int bHigh, int nId);   // 0x00000001402B5C00
// iblis: differs only the signed byte at 0x8C is read here
struct Record_14006CAE0 { char pad00[0x3F]; unsigned char nFlags; char pad40[0x80 - 0x40]; short nType1; short nType2; };
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
// iblis: differs only the flags at 0x3F and the two item types at 0x80 are read here
int sub_0000000140273980(void* pObject, int nType);   // 0x0000000140273980

__forceinline Record_14025BCE0* ItemsTxt(Unit_1401697D0* pItem)
{
    if (pItem->nType != 4)
        return nullptr;
    return sub_000000014025BCE0(pItem->nVersion, pItem->nClassId);
}
__forceinline ItemTypeRecord* ItemType(Unit_1401697D0* pItem)
{
    if (pItem->nType != 4)
        return nullptr;
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->nVersion, pItem->nClassId);
    int nType = -1;
    if (pRecord)
        nType = pRecord->wType;
    return sub_000000014026DAD0(pItem->nVersion, nType);
}
__forceinline unsigned char ItemEquiv(Unit_1401697D0* pItem)
{
    if (ItemTypeRecord* pType = ItemType(pItem))
        return pType->nEquiv;
    return 8;
}

__forceinline int CheckItemFlag(Unit_1401697D0* pItem, int nFlag)
{
    if (pItem->nType == 4 && pItem->pItemData)
        return pItem->pItemData->dwFlags & nFlag;
    return 0;
}

__forceinline int PlayerEquiv(Unit_1401697D0* pPlayer)
{
    if (pPlayer->nType == 1 && (pPlayer->dwFlags & 0x200))
    {
        Record_1402B5C00* pRecord = sub_00000001402B5C00(pPlayer->nVersion, pPlayer->nVersion != 1, pPlayer->nClassId);
        if (pRecord && pRecord->nValue >= 0)
            return pRecord->nValue;
    }
    return 8;
}
__forceinline unsigned char ClampedEquiv(Unit_1401697D0* pItem)
{
    unsigned char nItem = ItemEquiv(pItem);
    if (nItem >= 8)
        nItem = 8;
    return nItem;
}
__forceinline bool SameEquiv(Unit_1401697D0* pPlayer, Unit_1401697D0* pItem)
{
    int nEquiv = 8;
    int nItem;
    ItemTypeRecord* pOther = ItemType(pItem);
    if (pOther && pOther->nEquiv < nEquiv)
        nItem = pOther->nEquiv;
    else
        nItem = nEquiv;
    if (pPlayer->nType == 1 && (pPlayer->dwFlags & 0x200))
    {
        Record_1402B5C00* pRecord = sub_00000001402B5C00(pPlayer->nVersion, pPlayer->nVersion != 1, pPlayer->nClassId);
        if (pRecord && pRecord->nValue >= 0)
            nEquiv = pRecord->nValue;
    }
    return nItem == nEquiv;
}
__forceinline bool CheckEquiv(Unit_1401697D0* pPlayer, Unit_1401697D0* pItem)
{
    ItemTypeRecord* pType = ItemType(pItem);
    return !pType || pType->nEquiv >= 8 || SameEquiv(pPlayer, pItem);
}
__forceinline Record_14025BCE0* ItemsRecord(Unit_1401697D0* pItem)
{
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->nVersion, pItem->nClassId);
    D2_ASSERT(pRecord);
    return pRecord;
}
__forceinline int ClassFlag(Record_14006CAE0* pClass, int nFlag)
{
    return pClass->nFlags & nFlag;
}
__forceinline bool CheckClassFlag(Unit_1401697D0* pPlayer, Unit_1401697D0* pItem)
{
    const unsigned char nVersion = pPlayer->nVersion;
    Record_14006CAE0* pClass;
    return pItem->nType != 4 || !ItemsRecord(pItem)->bClassSpecific
        || !(pClass = sub_000000014006CAE0(nVersion, pPlayer->nClassId)) || !ClassFlag(pClass, 0x20);
}
static __forceinline bool CheckClass(Unit_1401697D0* pPlayer, Unit_1401697D0* pItem)
{
    const bool bAllowed = CheckEquiv(pPlayer, pItem);

    if (sub_0000000140273980(pItem, 3) || sub_0000000140273980(pItem, 0x25))
        return bAllowed;

    const bool bClassOk = CheckClassFlag(pPlayer, pItem);

    int nType1 = -1;
    int nType2 = -1;
    if (pPlayer->nType == 1)
    {
        if (Record_14006CAE0* pClass = sub_000000014006CAE0(pPlayer->nVersion, pPlayer->nClassId))
        {
            nType1 = pClass->nType1;
            nType2 = pClass->nType2;
        }
    }

    if (!bAllowed || !bClassOk)
        return false;
    if (nType1 != -1 && sub_0000000140273980(pItem, nType1))
        return true;
    if (nType2 != -1 && sub_0000000140273980(pItem, nType2))
        return true;
    return false;
}

// 0x00000001401697D0
bool sub_00000001401697D0(Unit_1401697D0* pPlayer, Unit_1401697D0* pItem)
{
    if (g_0000000141E11688 && g_0000000141E11688->n5C == 1)
        return false;
    if (!pPlayer || !pItem || !(pPlayer->dwFlags & 0x200))
        return false;
    if (!CheckItemFlag(pItem, 0x10))
        return false;
    if (CheckItemFlag(pItem, 0x100))
        return false;

    return CheckClass(pPlayer, pItem);
}
