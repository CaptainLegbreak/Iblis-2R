#include "D2Assert.h"
struct Table_140761FF0;
int sub_0000000140761FF0(const Table_140761FF0* pTable, unsigned int nKey);   // 0x0000000140761FF0
struct Record_140214DE0;
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
struct D2DataTablesStrc
{
    char unk0x000[0x258];
    Table_140761FF0* pItemCodes;            // 0x258
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct ItemRecord_14023B140
{
    char unk0x00[0x84];
    unsigned int aCodes[3];                 // 0x84: the item in its normal, exceptional and elite forms
};
struct Wanted_14023B140
{
    unsigned char nVersion;                 // 0x00
    char unk0x01[7];
    const ItemRecord_14023B140* pRecord;    // 0x08
};

static __forceinline bool Matches(const D2DataTablesStrc* pTables, const unsigned int& nCode, const unsigned int& nWanted) { return nCode == nWanted && sub_0000000140761FF0(pTables->pItemCodes, nCode) >= 0; }

// Whether an item is of the same line as the wanted one: any of its three codes is one of the wanted item's.
// 0x000000014023B140
bool sub_000000014023B140(const Wanted_14023B140* pWanted, unsigned int nItem)
{
    const unsigned char nVersion = pWanted->nVersion;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    const D2DataTablesStrc* const pTables = g_aDataTables[nVersion].pDataTables;
    const ItemRecord_14023B140* const pRecord = (const ItemRecord_14023B140*)sub_0000000140214DE0(nVersion, nItem);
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
