#include "D2Assert.h"

// After Iblis-Codex's ITEMS_AssignLegacySpecialProperties (1.14d 0x00556D80, Source/D2Game/ITEMS/Items.cpp).

struct D2GameStrc;
struct Context;
struct Record_14025BCE0;

struct D2ItemDataStrc
{
    char _unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char _unk0x1C[0x4E - 0x1C];
    unsigned short w4E;                     // 0x4E
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x10 - 0x08];
    D2ItemDataStrc* pItemData;              // 0x10
    char _unk0x18[0x1BD - 0x18];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2ItemDropStrc
{
    D2UnitStrc* pUnit;                      // 0x00
    char _unk0x08[0x50 - 0x08];
    int nItemIndex;                         // 0x50
};

struct D2ItemsTxtCode_140329090
{
    char _unk0x00[0x80];
    unsigned int dwCode;                    // 0x80
};

struct D2BooksTxt
{
    char _unk0x00[0x18];
    unsigned int dwScrollSpellCode;         // 0x18
    unsigned int dwBookSpellCode;           // 0x1C
};

struct D2BooksVector_140329090
{
    D2BooksTxt* pBooksTxt;                  // 0x00
    unsigned long long nBooksTxtRecordCount; // 0x08
};

struct D2DataTablesStrc
{
    char _unk0x00[0x1690];
    D2BooksVector_140329090 tBooks;         // 0x1690
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

int sub_000000014026E6D0(D2UnitStrc* pItem);   // 0x000000014026E6D0
void sub_0000000140328AB0(D2GameStrc* pGame, D2UnitStrc* pItem, D2ItemDropStrc* pDrop);   // 0x0000000140328AB0
// iblis: differs the same object under the type this unit uses
void sub_0000000140328820(D2GameStrc* pGame, D2UnitStrc* pItem, D2ItemDropStrc* pItemDrop);   // 0x0000000140328820
void sub_0000000140273BC0(D2UnitStrc* item, int fileIndex);   // 0x0000000140273BC0
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
void sub_00000001403CAC70(D2UnitStrc* item, Context* context);   // 0x00000001403CAC70

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
    {
        pItem->pItemData->dwItemFlags |= dwFlag;
    }
}

inline void ITEMS_AssignSuffix(D2UnitStrc* pItem, unsigned short nSuffix)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
    {
        pItem->pItemData->w4E = (unsigned short)nSuffix;
    }
}

__forceinline unsigned short ITEMS_FindBookRecordIndex(D2UnitStrc* pItem, int bScroll)
{
    D2_ASSERT(pItem && pItem->nDataSet >= 1 && pItem->nDataSet <= 3);
    D2DataTablesStrc* pDataTables = g_aDataTables[pItem->nDataSet].pDataTables;
    D2BooksVector_140329090* pBooks = &pDataTables->tBooks;
    D2ItemsTxtCode_140329090* pItemsTxtRecord = (D2ItemsTxtCode_140329090*)sub_000000014025BCE0(pItem->nDataSet, pItem->dwClassId);
    if (!pBooks)
    {
        return 0xFFFF;
    }

    unsigned long long nIndex = pBooks->nBooksTxtRecordCount;
    if (pItemsTxtRecord)
    {
        const D2BooksTxt* pBooksTxt = pBooks->pBooksTxt;
        for (unsigned long long i = 0; i < pBooks->nBooksTxtRecordCount; ++i)
        {
            if (bScroll ? pItemsTxtRecord->dwCode == pBooksTxt[i].dwScrollSpellCode : pItemsTxtRecord->dwCode == pBooksTxt[i].dwBookSpellCode)
            {
                nIndex = i;
                break;
            }
        }
    }
    return (unsigned short)nIndex;
}

// 0x0000000140329090
void ITEMS_AssignLegacySpecialProperties(D2GameStrc* pGame, D2UnitStrc* pItem, D2ItemDropStrc* pItemDrop)
{
    switch (sub_000000014026E6D0(pItem))
    {
    case 13:
        sub_0000000140328820(nullptr, pItem, pItemDrop);
        break;
    case 40:
    {
        int nItemIndex = pItemDrop->nItemIndex;
        if (pItemDrop->pUnit)
        {
            nItemIndex = pItemDrop->pUnit->dwClassId;
        }

        sub_0000000140273BC0(pItem, nItemIndex);
        break;
    }
    case 7:
    {
        int nItemIndex = pItemDrop->nItemIndex;
        if (pItemDrop->pUnit)
        {
            nItemIndex = pItemDrop->pUnit->dwClassId;
        }

        sub_0000000140273BC0(pItem, nItemIndex);
        ITEMS_SetItemFlag(pItem, 0x10000);
        break;
    }
    case 22:
        ITEMS_AssignSuffix(pItem, ITEMS_FindBookRecordIndex(pItem, 1));
        break;
    case 18:
        ITEMS_AssignSuffix(pItem, ITEMS_FindBookRecordIndex(pItem, 0));
        break;
    case 24:
    case 25:
    case 26:
    default:
        sub_00000001403CAC70(pItem, (Context*)pItemDrop);
        sub_0000000140328AB0(pGame, pItem, pItemDrop);
        break;
    }
}
