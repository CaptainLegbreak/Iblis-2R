#include "D2Assert.h"
struct D2ItemDataStrc
{
    char p00[0x4E];
    unsigned short w4E;                   // 0x4E
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char p004[0xC];
    D2ItemDataStrc* pItemData;              // 0x010
    char p018[0x1A5];
    unsigned char nVersion;                 // 0x1BD
};

struct D2BooksTxt
{
    char p00[0x8];
    int nScrollSkill;                       // 0x08
    int nBookSkill;                         // 0x0C
    char p10[0x10];
};

struct D2DataTablesStrc
{
    char p0000[0x1670];
    D2BooksTxt* pBooksTxt;                  // 0x1670
    unsigned long long nAffixes;   // 0x1678
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
int ITEMSIsA(void* pItem, int nItemType);   // 0x000000014022CD00
// iblis: differs the same object under the type this unit uses

inline unsigned int ITEMS_GetBook(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->w4E;
    return 0;
}

inline D2DataTablesStrc* DATATBLS_GetDataTables(const unsigned char& nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline D2BooksTxt* DATATBLS_GetBooksTxtRecord(unsigned char nVersion, unsigned short w4E)
{
    if (w4E >= DATATBLS_GetDataTables(nVersion)->nAffixes)
        return nullptr;
    return &DATATBLS_GetDataTables(nVersion)->pBooksTxt[w4E];
}

// The skill a scroll (type 22) or a book (type 18) casts, or -1.
// 0x00000001402CEF80
int sub_00000001402CEF80(D2UnitStrc* pItem)
{
    D2_ASSERT(pItem);
    if (!ITEMSIsA(pItem, 22) && !ITEMSIsA(pItem, 18))
        return -1;

    unsigned long long nVersion = pItem->nVersion;
    D2BooksTxt* pRecord = DATATBLS_GetBooksTxtRecord(nVersion, ITEMS_GetBook(pItem));
    if (!pRecord)
        return -1;
    if (ITEMSIsA(pItem, 22))
        return pRecord->nScrollSkill;
    if (ITEMSIsA(pItem, 18))
        return pRecord->nBookSkill;
    return -1;
}
