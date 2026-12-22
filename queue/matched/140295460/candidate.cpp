#include "D2Assert.h"
// A unit, as far as this function reads it.
struct Unit_140295460
{
    char unk0x000[0x1BD];
    unsigned char nVersion;                 // 0x1BD
};
struct Entry_140254A60
{
    char unk0x00[0x1C];
    int state;                              // 0x1C
};
struct Tables_140295460
{
    char unk0x000[0x390];
    void* pItem;                            // 0x390
    char unk0x398[0x4B8 - 0x398];
    short* pStates;                         // 0x4B8
    unsigned long long nStates;             // 0x4C0
};
struct D2DataTablesSlotStrc
{
    Tables_140295460* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
int sub_000000014029D720(Unit_140295460* pUnit, void* pEntry);   // 0x000000014029D720
// iblis: differs the result is tested as a 32-bit number here
unsigned int sub_000000014029D380(Unit_140295460* pUnit, int nState);   // 0x000000014029D380
// iblis: differs the same unit, through the fields this file names
Entry_140254A60* sub_0000000140254A60(Unit_140295460* pUnit, int nState);   // 0x0000000140254A60
// iblis: differs the same unit, through the fields this file names
void sub_0000000140252850(unsigned char nVersion, void* pStatList);   // 0x0000000140252850
void STATLIST_FreeStatList(unsigned char nVersion, Entry_140254A60* pStatList);   // 0x0000000140253270
// iblis: differs the same stat list, through the fields this file names
struct D2UnitStrc;
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0

// Ends every state of a kind on a unit that has one, with the stat lists that belong to them.
// 0x0000000140295460
bool sub_0000000140295460(Unit_140295460* pUnit)
{
    // non-original: one check where there were two, whose failures the link merged into one block
    D2_ASSERT(pUnit && pUnit->nVersion >= 1 && pUnit->nVersion <= 3);
    if (!sub_000000014029D720(pUnit, g_aDataTables[pUnit->nVersion].pDataTables->pItem))
        return false;
    const unsigned char nVersion = pUnit->nVersion;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    Tables_140295460* const pTables = g_aDataTables[nVersion].pDataTables;
    const short* const pEnd = pTables->pStates + pTables->nStates;
    for (const short* p = pTables->pStates; p != pEnd; ++p)
    {
        const int nState = *p;
        if (sub_000000014029D380(pUnit, nState))
        {
            Entry_140254A60* const pStats = sub_0000000140254A60(pUnit, nState);
            if (pStats)
            {
                sub_0000000140252850(pUnit->nVersion, pStats);
                if (pStats->state >= 0)
                    STATLIST_FreeStatList(nVersion, pStats);
            }
            sub_000000014029D1C0((D2UnitStrc*)pUnit, nState, 0);
        }
    }
    return true;
}
