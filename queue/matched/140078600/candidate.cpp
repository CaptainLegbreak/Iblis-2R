#include "D2Assert.h"
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};
// iblis: differs each slot is 0x10 bytes (the index is scaled by 16)
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(unsigned char nType, int nId);   // 0x000000014006CD90
struct Record_140078600 { char aUnk00[0x12C]; };
struct Tables_140078600 { char aUnk0000[0x11C8]; Record_140078600* pRecords; unsigned long long nRecords; };
struct Entry_140078600 { char aUnk000[0x23C]; short nIndex; };
// 0x0000000140078600
Record_140078600* sub_0000000140078600(unsigned char nType, int nId)
{
    Entry_140078600* pEntry = (Entry_140078600*)sub_000000014006CD90(nType, nId);
    if (!pEntry)
        return 0;
    // non-original qualified single read of the same immutable signed-short index, preserving its genuine pre-assert read phase; no extra access/store.
    short nIndex = *static_cast<const volatile short*>(&pEntry->nIndex);
    D2_ASSERT(nType >= 1 && nType <= 3);
    if (nIndex < 0)
        return 0;
    Tables_140078600* pTables = (Tables_140078600*)g_aDataTables[nType].pDataTables;
    if(static_cast<unsigned long long>(nIndex)>=pTables->nRecords)return nullptr;
    return &pTables->pRecords[static_cast<unsigned long long>(nIndex)];
}
