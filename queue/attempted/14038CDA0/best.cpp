#include "D2Assert.h"

// Dispatches a unit event to its handler. Events 3, 4, 5, 8, 9 and 12 always go through; any other event on a
// player, monster or missile is held back while the unit's stat list marks it frozen (a states table with more
// than one entry, a negative owner and the 2 flag), unless the unit is in a mode or state that still takes events.
struct StatList_14038CDA0
{
    char pad000[0x1C];
    int nOwnerId;                       // 0x01C
    char pad020[0xB10];
    unsigned char nFlags;               // 0xB30
};

struct Unit_14038CDA0
{
    int dwUnitType;                     // 0x000
    char pad004[0x08];
    int dwMode;                         // 0x00C
    char pad010[0x78];
    StatList_14038CDA0* stats;          // 0x088
    char pad090[0x94];
    unsigned int dwFlags;               // 0x124
    unsigned int dwFlagEx;              // 0x128
    char pad12C[0x91];
    unsigned char tableIndex;           // 0x1BD
};

struct D2DataTablesStrc { char padding[0x2D0]; int nStatesTxtRecordCount; };
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;      // 0x00
    void* pUnused;                      // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

typedef void (*UnitEventFn_14038CDA0)(void* pGame, Unit_14038CDA0* pUnit, int nArg, int nArg2, int nArg3);
extern UnitEventFn_14038CDA0 const g_00000001416462F0[];   // 0x00000001416462F0

inline D2DataTablesStrc* GetDataTables_14038CDA0(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// 0x000000014038CDA0
void sub_000000014038CDA0(void* pGame, Unit_14038CDA0* pUnit, int nEvent, int nArg, int nArg2, int nArg3)
{
    if ((unsigned int)nEvent > 14)
        return;
    switch (nEvent)
    {
    case 3:
    case 4:
    case 5:
    case 8:
    case 9:
    case 12:
        break;
    default:
        if (pUnit && (pUnit->dwUnitType == 0 || pUnit->dwUnitType == 1 || pUnit->dwUnitType == 3)
            && GetDataTables_14038CDA0(pUnit->tableIndex)->nStatesTxtRecordCount > 1)
        {
            StatList_14038CDA0* pStats = pUnit->stats;
            if (pStats && pStats->nOwnerId < 0 && (pStats->nFlags & 2) && !(pUnit->dwFlags & 0x10000))
            {
                if (pUnit->dwUnitType == 0)
                {
                    if (pUnit->dwMode != 0 && pUnit->dwMode != 0x11)
                        return;
                }
                else if (pUnit->dwUnitType == 1)
                {
                    if (pUnit->dwMode != 0 && pUnit->dwMode != 0xC)
                        return;
                }
                else if (!(pUnit->dwFlagEx & 0x4000000))
                    return;
            }
        }
        break;
    }
    if (UnitEventFn_14038CDA0 pfnHandler = g_00000001416462F0[nEvent])
        pfnHandler(pGame, pUnit, nArg, nArg2, nArg3);
}
