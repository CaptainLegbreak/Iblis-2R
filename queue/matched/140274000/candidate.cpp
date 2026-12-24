#include "D2Assert.h"

struct MonStatsRecord_140273F80
{
    char aData[0x44];
};

struct D2DataTablesStrc
{
    char unk0x00[0x12A8];
    MonStatsRecord_140273F80* pLinkedMonRecords;        // 0x12E0
    int nLinkedMonRecords;                      // 0x12E8
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Record_14026CC70
{
    int n00;                                // 0x00
    short nIndex;                           // 0x04
    char aData[0x34 - 0x06];
};

Record_14026CC70* sub_000000014026CC70(unsigned char nVersion, int nIndex);   // 0x000000014026CC70

// Looks up the record that entry nId of the version's table points at; null when there is none or the index is out of range.
// 0x0000000140274000
MonStatsRecord_140273F80* sub_0000000140274000(unsigned char nVersion, int nId)
{
    Record_14026CC70* pSource = sub_000000014026CC70(nVersion, nId);
    if (pSource)
    {
        short nIndex = pSource->nIndex;
        if (nIndex >= 0)
        {
            D2_ASSERT(nVersion >= 1 && nVersion <= 3);
            D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
            if (nIndex < pDataTables->nLinkedMonRecords)
                return &pDataTables->pLinkedMonRecords[nIndex];
        }
    }
    return nullptr;
}
