#include "D2Assert.h"
struct Settings_077F30
{
    char pad00[0x5C];
    unsigned char n5C;              // 0x5C
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

struct ItemData_14013B3D0 { char pad00[0x18]; unsigned int dwFlags; };
struct Unit_14013B3D0
{
    int nType;                              // 0x000
    int nClassId;                           // 0x004
    char pad008[0x10 - 0x08];
    ItemData_14013B3D0* pItemData;          // 0x010
    char pad018[0x124 - 0x18];
    unsigned int dwFlags;                   // 0x124
    char pad128[0x1BD - 0x128];
    unsigned char nVersion;                 // 0x1BD
};
struct Record_140214DE0 { char pad000[0x12B]; unsigned char bClassSpecific; char pad12C[2]; short wType; };
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
// iblis: differs only the class flag at 0x12B and the type at 0x12E are read here
struct ItemTypeRecord { char pad00[0x20]; unsigned char nEquiv; };
ItemTypeRecord* sub_0000000140226B90(unsigned char nVersion, int nId);   // 0x0000000140226B90
// iblis: differs only the byte at 0x20 is read here
struct Record_14026DE80 { char pad00[0x8C]; signed char nValue; };
Record_14026DE80* sub_000000014026DE80(unsigned char nVersion, int bHigh, int nId);   // 0x000000014026DE80
// iblis: differs only the signed byte at 0x8C is read here
struct Record_1400670E0 { char pad00[0x3F]; unsigned char nFlags; char pad40[0x80 - 0x40]; short nType1; short nType2; };
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
// iblis: differs only the flags at 0x3F and the two item types at 0x80 are read here
int sub_000000014022CD00(void* pObject, int nType);   // 0x000000014022CD00

__forceinline Record_140214DE0* ItemsTxt(Unit_14013B3D0* pItem)
{
    if (pItem->nType != 4)
        return nullptr;
    return sub_0000000140214DE0(pItem->nVersion, pItem->nClassId);
}
__forceinline ItemTypeRecord* ItemType(Unit_14013B3D0* pItem)
{
    if (pItem->nType != 4)
        return nullptr;
    Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->nVersion, pItem->nClassId);
    int nType = -1;
    if (pRecord)
        nType = pRecord->wType;
    return sub_0000000140226B90(pItem->nVersion, nType);
}
__forceinline unsigned char ItemEquiv(Unit_14013B3D0* pItem)
{
    if (ItemTypeRecord* pType = ItemType(pItem))
        return pType->nEquiv;
    return 8;
}

__forceinline int CheckItemFlag(Unit_14013B3D0* pItem, int nFlag)
{
    if (pItem->nType == 4 && pItem->pItemData)
        return pItem->pItemData->dwFlags & nFlag;
    return 0;
}

__forceinline int PlayerEquiv(Unit_14013B3D0* pPlayer)
{
    if (pPlayer->nType == 1 && (pPlayer->dwFlags & 0x200))
    {
        Record_14026DE80* pRecord = sub_000000014026DE80(pPlayer->nVersion, pPlayer->nVersion != 1, pPlayer->nClassId);
        if (pRecord && pRecord->nValue >= 0)
            return pRecord->nValue;
    }
    return 8;
}
__forceinline unsigned char ClampedEquiv(Unit_14013B3D0* pItem)
{
    unsigned char nItem = ItemEquiv(pItem);
    if (nItem >= 8)
        nItem = 8;
    return nItem;
}
__forceinline bool SameEquiv(Unit_14013B3D0* pPlayer, Unit_14013B3D0* pItem)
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
        Record_14026DE80* pRecord = sub_000000014026DE80(pPlayer->nVersion, pPlayer->nVersion != 1, pPlayer->nClassId);
        if (pRecord && pRecord->nValue >= 0)
            nEquiv = pRecord->nValue;
    }
    return nItem == nEquiv;
}
__forceinline bool CheckEquiv(Unit_14013B3D0* pPlayer, Unit_14013B3D0* pItem)
{
    ItemTypeRecord* pType = ItemType(pItem);
    return !pType || pType->nEquiv >= 8 || SameEquiv(pPlayer, pItem);
}
__forceinline Record_140214DE0* ItemsRecord(Unit_14013B3D0* pItem)
{
    Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->nVersion, pItem->nClassId);
    D2_ASSERT(pRecord);
    return pRecord;
}
__forceinline int ClassFlag(Record_1400670E0* pClass, int nFlag)
{
    return pClass->nFlags & nFlag;
}
__forceinline bool CheckClassFlag(Unit_14013B3D0* pPlayer, Unit_14013B3D0* pItem)
{
    const unsigned char nVersion = pPlayer->nVersion;
    Record_1400670E0* pClass;
    return pItem->nType != 4 || !ItemsRecord(pItem)->bClassSpecific
        || !(pClass = sub_00000001400670E0(nVersion, pPlayer->nClassId)) || !ClassFlag(pClass, 0x20);
}
static __forceinline bool CheckClass(Unit_14013B3D0* pPlayer, Unit_14013B3D0* pItem)
{
    const bool bAllowed = CheckEquiv(pPlayer, pItem);

    if (sub_000000014022CD00(pItem, 3) || sub_000000014022CD00(pItem, 0x25))
        return bAllowed;

    const bool bClassOk = CheckClassFlag(pPlayer, pItem);

    int nType1 = -1;
    int nType2 = -1;
    if (pPlayer->nType == 1)
    {
        if (Record_1400670E0* pClass = sub_00000001400670E0(pPlayer->nVersion, pPlayer->nClassId))
        {
            nType1 = pClass->nType1;
            nType2 = pClass->nType2;
        }
    }

    if (!bAllowed || !bClassOk)
        return false;
    if (nType1 != -1 && sub_000000014022CD00(pItem, nType1))
        return true;
    if (nType2 != -1 && sub_000000014022CD00(pItem, nType2))
        return true;
    return false;
}

// 0x000000014013B3D0
bool sub_000000014013B3D0(Unit_14013B3D0* pPlayer, Unit_14013B3D0* pItem)
{
    if (g_0000000141D22448 && g_0000000141D22448->n5C == 1)
        return false;
    if (!pPlayer || !pItem || !(pPlayer->dwFlags & 0x200))
        return false;
    if (!CheckItemFlag(pItem, 0x10))
        return false;
    if (CheckItemFlag(pItem, 0x100))
        return false;

    return CheckClass(pPlayer, pItem);
}
