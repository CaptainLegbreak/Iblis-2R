#include "D2Assert.h"
// A unit, as far as this function reads it.
struct Unit_14024E4A0
{
    char unk0x000[0x1BD];
    unsigned char nVersion;                 // 0x1BD
};
struct Entry_14020EC20
{
    char unk0x00[0x1C];
    int state;                              // 0x1C
};
struct Tables_14024E4A0
{
    char unk0x000[0x390];
    void* pItem;                            // 0x390
    char unk0x398[0x4B8 - 0x398];
    short* pStates;                         // 0x4B8
    unsigned long long nStates;             // 0x4C0
};
struct D2DataTablesSlotStrc
{
    Tables_14024E4A0* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
int sub_0000000140255A00(Unit_14024E4A0* pUnit, void* pEntry);   // 0x0000000140255A00
// iblis: differs the result is tested as a 32-bit number here
unsigned int sub_0000000140255660(Unit_14024E4A0* pUnit, int nState);   // 0x0000000140255660
// iblis: differs the same unit, through the fields this file names
Entry_14020EC20* sub_000000014020EC20(Unit_14024E4A0* pUnit, int nState);   // 0x000000014020EC20
// iblis: differs the same unit, through the fields this file names
void sub_000000014020D2B0(unsigned char nVersion, void* pStatList);   // 0x000000014020D2B0
void STATLIST_FreeStatList(unsigned char nVersion, Entry_14020EC20* pStatList);   // 0x000000014020D610
// iblis: differs the same stat list, through the fields this file names
struct D2UnitStrc;
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0

// Ends every state of a kind on a unit that has one, with the stat lists that belong to them.
// 0x000000014024E4A0
bool sub_000000014024E4A0(Unit_14024E4A0* pUnit)
{
    // non-original: one check where there were two, whose failures the link merged into one block
    D2_ASSERT(pUnit && pUnit->nVersion >= 1 && pUnit->nVersion <= 3);
    if (!sub_0000000140255A00(pUnit, g_aDataTables[pUnit->nVersion].pDataTables->pItem))
        return false;
    const unsigned char nVersion = pUnit->nVersion;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    Tables_14024E4A0* const pTables = g_aDataTables[nVersion].pDataTables;
    const short* const pEnd = pTables->pStates + pTables->nStates;
    for (const short* p = pTables->pStates; p != pEnd; ++p)
    {
        const int nState = *p;
        if (sub_0000000140255660(pUnit, nState))
        {
            Entry_14020EC20* const pStats = sub_000000014020EC20(pUnit, nState);
            if (pStats)
            {
                sub_000000014020D2B0(pUnit->nVersion, pStats);
                if (pStats->state >= 0)
                    STATLIST_FreeStatList(nVersion, pStats);
            }
            sub_00000001402554A0((D2UnitStrc*)pUnit, nState, 0);
        }
    }
    return true;
}
