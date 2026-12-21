#include "D2Assert.h"

struct MonStatsRecord_1402BBF90
{
    char aData[0x78];
};

struct D2DataTablesStrc
{
    char unk0x00[0x12E0];
    MonStatsRecord_1402BBF90* pLinkedMonRecords;        // 0x12E0
    int nLinkedMonRecords;                      // 0x12E8
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct Record_1402B49F0
{
    int n00;                                // 0x00
    short nIndex;                           // 0x04
    char aData[0x34 - 0x06];
};

Record_1402B49F0* sub_00000001402B49F0(unsigned char nVersion, int nIndex);   // 0x00000001402B49F0

// Looks up the record that entry nId of the version's table points at; null when there is none or the index is out of range.
// 0x00000001402BC010
MonStatsRecord_1402BBF90* sub_00000001402BC010(unsigned char nVersion, int nId)
{
    Record_1402B49F0* pSource = sub_00000001402B49F0(nVersion, nId);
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
