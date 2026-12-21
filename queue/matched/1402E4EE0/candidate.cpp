#include "D2Assert.h"
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};
// iblis: differs each slot is 0x10 bytes (the index is scaled by 16)
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
struct Record1402E4EE0
{
    char _unk0x00[0xC0];
    unsigned char nBase;            // 0xC0
    unsigned char nPerLevel;        // 0xC1
    char _unk0xC2[0x1CC - 0xC2];
};
struct Tables1402E4EE0
{
    char _unk0x00[0x1158];
    Record1402E4EE0* pRecords;      // 0x1158
    unsigned long long nRecords;    // 0x1160
};

// Returns record nIndex's base plus its per-level amount times nLevel in eighths, or 0 when out of range.
// 0x00000001402E4EE0
int sub_00000001402E4EE0(unsigned char nSlot, int nIndex, int nLevel)
{
    D2_ASSERT(nSlot >= 1 && nSlot <= 3);
    if (nIndex < 0)
        return 0;
    Tables1402E4EE0* pTables = (Tables1402E4EE0*)g_aDataTables[nSlot].pDataTables;
    if ((unsigned long long)nIndex >= pTables->nRecords)
        return 0;
    Record1402E4EE0* pRecord = &pTables->pRecords[nIndex];
    return pRecord->nBase + pRecord->nPerLevel * nLevel / 8;
}
