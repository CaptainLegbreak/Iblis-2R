#include "D2Assert.h"
struct Table_1407D2F30;
int sub_00000001407D2F30(const Table_1407D2F30* pTable, unsigned int nKey);   // 0x00000001407D2F30
struct Record_14025BCE0;
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
struct D2DataTablesStrc
{
    char unk0x000[0x258];
    Table_1407D2F30* pItemCodes;            // 0x258
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct ItemRecord_1402820E0
{
    char unk0x00[0x84];
    unsigned int aCodes[3];                 // 0x84: the item in its normal, exceptional and elite forms
};
struct Wanted_1402820E0
{
    unsigned char nVersion;                 // 0x00
    char unk0x01[7];
    const ItemRecord_1402820E0* pRecord;    // 0x08
};

static __forceinline bool Matches(const D2DataTablesStrc* pTables, const unsigned int& nCode, const unsigned int& nWanted) { return nCode == nWanted && sub_00000001407D2F30(pTables->pItemCodes, nCode) >= 0; }

// Whether an item is of the same line as the wanted one: any of its three codes is one of the wanted item's.
// 0x00000001402820E0
bool sub_00000001402820E0(const Wanted_1402820E0* pWanted, unsigned int nItem)
{
    const unsigned char nVersion = pWanted->nVersion;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    const D2DataTablesStrc* const pTables = g_aDataTables[nVersion].pDataTables;
    const ItemRecord_1402820E0* const pRecord = (const ItemRecord_1402820E0*)sub_000000014025BCE0(nVersion, nItem);
    return pRecord && (Matches(pTables, pRecord->aCodes[0], pWanted->pRecord->aCodes[0]) ||
        Matches(pTables, pRecord->aCodes[0], pWanted->pRecord->aCodes[1]) ||
        Matches(pTables, pRecord->aCodes[0], pWanted->pRecord->aCodes[2]) ||
        Matches(pTables, pRecord->aCodes[1], pWanted->pRecord->aCodes[0]) ||
        Matches(pTables, pRecord->aCodes[1], pWanted->pRecord->aCodes[1]) ||
        Matches(pTables, pRecord->aCodes[1], pWanted->pRecord->aCodes[2]) ||
        Matches(pTables, pRecord->aCodes[2], pWanted->pRecord->aCodes[0]) ||
        Matches(pTables, pRecord->aCodes[2], pWanted->pRecord->aCodes[1]) ||
        Matches(pTables, pRecord->aCodes[2], pWanted->pRecord->aCodes[2]));
}
// attempt 2
