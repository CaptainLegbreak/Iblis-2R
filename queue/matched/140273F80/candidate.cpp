#include "D2Assert.h"

struct MonsterRecord
{
    unsigned char reserved[0x60];
    short nLinkedIndex;                     // 0x60
};

MonsterRecord* sub_00000001400670E0(unsigned char, int);   // 0x00000001400670E0

struct MonStatsRecord_140273F80
{
    unsigned char reserved[0x44];
};

struct D2DataTablesStrc
{
    char unk0x000[0x12A8];
    MonStatsRecord_140273F80* pLinkedMonRecords;   // 0x12E0 (0x78-byte records; likely monstats2)
    int nLinkedMonRecords;                       // 0x12E8
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

// Returns the record that a monster's class points to, or null when it has none or the index is past the end.
// 0x0000000140273F80
MonStatsRecord_140273F80* sub_0000000140273F80(unsigned char nVersion, short nClassId)
{
    MonsterRecord* pMonster = sub_00000001400670E0(nVersion, nClassId);
    if (!pMonster)
        return 0;
    short nIndex = pMonster->nLinkedIndex;
    if (nIndex < 0)
        return 0;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
    if (nIndex >= pDataTables->nLinkedMonRecords)
        return 0;
    return &pDataTables->pLinkedMonRecords[nIndex];
}
