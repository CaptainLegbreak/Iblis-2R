// Takes from a unit every state that the given kind of change clears (all of them, or those a player or a monster loses),
// marks those states as updated and refreshes the unit's overlay.
#include "D2Assert.h"
struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nFlagCount;                           // 0x2D0
    char unk0x2D4[0x9C];
    int* pPlayerMask;                       // 0x370
    int* pMonsterMask;                      // 0x378
    int* pAllMask;                          // 0x380
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct StatList_140255850
{
    char unk0x000[0x1C];
    int nFlags;                             // 0x01C
    char unk0x020[0xAD0];
    int aStates[1];                         // 0xB30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x004[0x84];
    StatList_140255850* stats;              // 0x088
    char unk0x090[0x12D];
    unsigned char tableIndex;               // 0x1BD
};
struct Unit14020F2F0;
int* sub_000000014020F2F0(Unit14020F2F0* pUnit);   // 0x000000014020F2F0
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

static __forceinline int* GetStates(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    StatList_140255850* pStats = pUnit->stats;
    if (!pStats)
        return nullptr;
    if (pStats->nFlags >= 0)
        return nullptr;
    return pStats->aStates;
}
static __forceinline unsigned char GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}
static __forceinline D2DataTablesStrc* GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// 0x0000000140255850
void sub_0000000140255850(D2UnitStrc* pUnit, int bAll)
{
    int* pUpdated = sub_000000014020F2F0((Unit14020F2F0*)pUnit);
    int* pStates = GetStates(pUnit);
    if (!pUpdated || !pStates)
        return;
    D2DataTablesStrc* pTables = GetDataTables(GetVersion(pUnit));
    const int nWords = (pTables->nFlagCount + 31) / 32;
    if (bAll)
    {
#pragma loop(no_vector)
        for (int i = 0; i < nWords; ++i)
        {
            pUpdated[i] |= ~pTables->pAllMask[i] & pStates[i];
            pStates[i] &= pTables->pAllMask[i];
        }
    }
    else
    {
        if (pUnit->dwUnitType == 0)
        {
#pragma loop(no_vector)
            for (int i = 0; i < nWords; ++i)
            {
                pUpdated[i] |= ~pTables->pPlayerMask[i] & pStates[i];
                pStates[i] &= pTables->pPlayerMask[i];
            }
        }
        else
        {
#pragma loop(no_vector)
            for (int i = 0; i < nWords; ++i)
            {
                pUpdated[i] |= ~pTables->pMonsterMask[i] & pStates[i];
                pStates[i] &= pTables->pMonsterMask[i];
            }
        }
    }
    sub_0000000140262540(pUnit);
}
