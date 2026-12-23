#include "D2Assert.h"

// Dispatches a unit event to its handler. Events 3, 4, 5, 8, 9 and 12 always go through; any other event on a
// player, monster or missile is held back while the unit's stat list marks it frozen (a states table with more
// than one entry, a negative owner and the 2 flag), unless the unit is in a mode or state that still takes events.
struct StatList_1403E5340
{
    char pad000[0x1C];
    int nOwnerId;                       // 0x01C
    char pad020[0xB10];
    unsigned char nFlags;               // 0xB30
};

enum Event_1403E5340 { EV_0 };
struct Unit_1403E5340
{
    int dwUnitType;                     // 0x000
    char pad004[0x08];
    int dwMode;                         // 0x00C
    char pad010[0x78];
    StatList_1403E5340* stats;          // 0x088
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
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

typedef void (*UnitEventFn_1403E5340)(void* pGame, Unit_1403E5340* pUnit, int nArg, int nArg2, int nArg3);
extern UnitEventFn_1403E5340 const g_00000001417335D0[];   // 0x00000001417335D0

inline D2DataTablesStrc* GetDataTables_1403E5340(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct UnitB
{
    unsigned int dwUnitType;
    unsigned int dwClassId;
    unsigned int dwId;
    unsigned int dwMode;
    char p10[0x118];
    unsigned int dwFlagEx;
};
inline int CheckState(Unit_1403E5340* pUnit, int nState)
{
    if (pUnit <= 0) return 0;
    if (pUnit) switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
    {
        if (nState < GetDataTables_1403E5340(pUnit->tableIndex)->nStatesTxtRecordCount)
        {
            StatList_1403E5340* pStats = pUnit->stats;
            if (pStats && pStats->nOwnerId < 0)
                return (reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStats) + 0xB30)[unsigned(nState) >> 5] & (1 << (nState & 31))) != 0;
        }
        break;
    }
    }
    return 0;
}

inline int GetUnitType(Unit_1403E5340* pUnit) { return pUnit ? pUnit->dwUnitType : 6; }
inline bool IsDead(Unit_1403E5340* pUnit)
{
    
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->dwMode == 0 |\
| pUnit->dwMode == 17;
    case 1:
        return pUnit->dwMode == 0 |\
| pUnit->dwMode == 12;
    default:
        return (pUnit->dwFlagEx & 0x4000000) != 0;
    }
}

inline bool CanHandle(Unit_1403E5340* pUnit, int nEvent)
{
    switch (nEvent)
    {
    case 3:
    case 4:
    case 5:
    case 8:
    case 9:
    case 12:
        return true;
    default:
        return !CheckState(pUnit, 1) |\
| (pUnit->dwFlags & 0x10000) |\
| IsDead(pUnit);
    }
}
inline void Call(void* pGame, Unit_1403E5340* pUnit, int nEvent, int nArg, int nArg2, int nArg3)
{
    if (UnitEventFn_1403E5340 pfnHandler = g_00000001417335D0[nEvent])
        pfnHandler(pGame, pUnit, nArg, nArg2, nArg3);
}

// 0x00000001403E5340
void sub_00000001403E5340(void* pGame, Unit_1403E5340* pUnit, int nEvent, int nArg, int nArg2, int nArg3)
{
    if ((unsigned int)nEvent > 14)
        return;
    if (!CanHandle(pUnit, nEvent))
        return;
    Call(pGame, pUnit, nEvent, nArg, nArg2, nArg3);
}
