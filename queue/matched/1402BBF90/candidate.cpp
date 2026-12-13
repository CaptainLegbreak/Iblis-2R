#include "D2Assert.h"

struct MonsterRecord
{
    unsigned char reserved[0x60];
    short nLinkedIndex;                     // 0x60
};

MonsterRecord* sub_000000014006CAE0(unsigned char, int);   // 0x000000014006CAE0

struct MonStatsRecord_1402BBF90
{
    unsigned char reserved[0x78];
};

struct D2DataTablesStrc
{
    char unk0x000[0x12E0];
    MonStatsRecord_1402BBF90* pLinkedMonRecords;   // 0x12E0 (0x78-byte records; likely monstats2)
    int nLinkedMonRecords;                       // 0x12E8
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141E14C40[];   // 0x0000000141E14C40

// Returns the record that a monster's class points to, or null when it has none or the index is past the end.
// 0x00000001402BBF90
MonStatsRecord_1402BBF90* sub_00000001402BBF90(unsigned char nVersion, short nClassId)
{
    MonsterRecord* pMonster = sub_000000014006CAE0(nVersion, nClassId);
    if (!pMonster)
        return 0;
    short nIndex = pMonster->nLinkedIndex;
    if (nIndex < 0)
        return 0;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_0000000141E14C40[nVersion].pDataTables;
    if (nIndex >= pDataTables->nLinkedMonRecords)
        return 0;
    return &pDataTables->pLinkedMonRecords[nIndex];
}
