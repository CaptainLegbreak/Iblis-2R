#include "D2Assert.h"
// Reads the unit's stat value for a stat id and shifts it right by that record's shift in the current data tables.
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};
// iblis: differs each slot is 0x10 bytes (the index is scaled by 16)
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0

struct Record_140D03BF0
{
    char aUnk000[0x14];
    unsigned char nShift;                   // 0x14
    char aUnk015[0x12F];
};

struct Tables_140D03BF0
{
    char aUnk0000[0x1290];
    Record_140D03BF0* pRecords;             // 0x1290
};

struct Unit;

struct Owner_140D03BF0
{
    char aUnk000[0x168];
    Unit* pUnit;                            // 0x168
};

int sub_0000000140254590(Unit* unit, int stat, unsigned short layer);   // 0x0000000140254590

// 0x0000000140D03BF0
int sub_0000000140D03BF0(Owner_140D03BF0* pOwner, short* pId)
{
    unsigned char nVersion = g_0000000141D67CD0;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    Tables_140D03BF0* pTables = (Tables_140D03BF0*)g_aDataTables[nVersion].pDataTables;
    int nValue = sub_0000000140254590(pOwner->pUnit, *pId, 0);
    return nValue >> pTables->pRecords[*pId].nShift;
}
