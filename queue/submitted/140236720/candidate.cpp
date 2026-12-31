#include "D2Assert.h"

struct D2ItemDataStrc
{
    char unk0x00[0x4E];
    unsigned short w4E;                 // 0x4E
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0xC];
    D2ItemDataStrc* pItemData;              // 0x010
    char unk0x18[0x1A5];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2BooksTxt
{
    char unk0x00[8];
    int nScrollSkill;                       // 0x08
    int nBookSkill;                         // 0x0C
    char unk0x10[0x10];
};
struct D2DataTablesStrc
{
    char unk0x00[0x1670];
    D2BooksTxt* pBooksTxt;                  // 0x1670
    unsigned long long nAffixes;   // 0x1678
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

int ITEMSIsA(D2UnitStrc* pItem, int nItemType);   // 0x000000014022CD00
// iblis: differs the same object, seen through the types this unit names

inline D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return nullptr;
    return pItem->pItemData;
}

inline unsigned short ITEMS_GetSuffix(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    if (!pItem->pItemData)
        return 0;
    return pItem->pItemData->w4E;

}

inline unsigned char UNITS_GetItemsTxtVersion(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
}

__forceinline D2BooksTxt* DATATBLS_GetBooksTxtRecord(unsigned char nVersion, int nBook)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pTables = g_aDataTables[nVersion].pDataTables;
    if (nBook >= 0 && nBook < pTables->nAffixes)
        return &pTables->pBooksTxt[nBook];
    return nullptr;
}

// The skill of a book or a scroll, -1 for any other item.
// 0x0000000140236720
int sub_0000000140236720(D2UnitStrc* pItem)
{
    int nSkill = -1;
    if (ITEMSIsA(pItem, 18))
    {
        D2BooksTxt* pBook = DATATBLS_GetBooksTxtRecord(UNITS_GetItemsTxtVersion(pItem), ITEMS_GetSuffix(pItem));
        D2_ASSERT(pBook);
        nSkill = pBook->nBookSkill;
    }
    else if (ITEMSIsA(pItem, 22))
    {
        D2BooksTxt* pBook = DATATBLS_GetBooksTxtRecord(UNITS_GetItemsTxtVersion(pItem), ITEMS_GetSuffix(pItem));
        D2_ASSERT(pBook);
        nSkill = pBook->nScrollSkill;
    }
    return nSkill;

}
