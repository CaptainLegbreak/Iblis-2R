#include <intrin.h>
#pragma intrinsic(_ReturnAddress)
// The verified helper of D2Assert.h, kept in the unit so that the compiler sees which registers it leaves alone.
// 0x000000014074FF70
static __declspec(noinline) const char* FOG_GetReturnAddress()
{
    return (const char*)_ReturnAddress();
}
void FOG_DisplayHalt(int nCategory, const char* szMessage, const char* pReturnAddress, int nLine);   // 0x000000014074FB60
extern "C" [[noreturn]] void __cdecl exit(int nCode);   // 0x00000001414E7F88
#define D2_ASSERT(expr) if (!(expr)) { FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0); exit(-1); }

struct D2StatListStrc
{
    char _unk0x00[0x1C];
    int nFlags;                             // 0x1C
    char _unk0x20[0xAF0 - 0x20];
    unsigned int aStates[8];                // 0xAF0
};
struct D2UnitStrc
{
    int nType;                              // 0x00
    char _unk0x04[0x88 - 4];
    D2StatListStrc* stats;            // 0x88
    char _unk0x90[0x160 - 0x90];
    D2UnitStrc* pRoomNext;                  // 0x160
    char _unk0x168[0x1BD - 0x168];
    unsigned char nDataSet;                 // 0x1BD
};
static __forceinline int UNITS_GetType(const D2UnitStrc* pUnit)
{
    int nType = 6;
    if (pUnit)
        nType = pUnit->nType;
    return nType;
}
struct D2RoomStrc
{
    char _unk0x00[0xA8];
    D2UnitStrc* pUnitFirst;                 // 0xA8
};
struct D2ActiveRoomStrc
{
    D2RoomStrc** ppRoomList;                // 0x00
    char _unk0x08[0x38];
    int nNumRooms;                          // 0x40
};
struct D2DataTablesStrc
{
    char _unk0x00[0x298];
    int nStatesTxtRecordCount;              // 0x298
};
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct Unit;
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void sub_00000001400CB3B0(D2UnitStrc* pUnit, int nMode);   // 0x00000001400CB3B0

static __forceinline D2DataTablesStrc* DATATBLS_Get(unsigned char nDataSet)
{
    D2_ASSERT(nDataSet == 1 || nDataSet == 2 || nDataSet == 3);
    return g_aDataTables[nDataSet].pDataTables;
}
static __forceinline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (UNITS_GetType(pUnit))
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    if (nState < 0 || nState >= DATATBLS_Get(pUnit->nDataSet)->nStatesTxtRecordCount)
        return false;
    D2StatListStrc* const pStats = pUnit->stats;
    if (!pStats || !(pStats->nFlags & 0x80000000))
        return false;
    if (pStats->aStates[nState >> 5] & (1u << (nState & 31)))
        return true;
    return false;
}
static __forceinline D2UnitStrc* ROOM_GetFirstUnit(D2RoomStrc* pRoom)
{
    D2_ASSERT(pRoom);
    return pRoom->pUnitFirst;
}

// Walks the monsters in the rooms around the player and ends state 63 on those that have it.
// Debug twin: 0x00000001404A2D50
// 0x00000001400D6320
void sub_00000001400D6320()
{
    if (!sub_000000014006B290(g_PlayerIndex))
        return;
    D2UnitStrc* const pPlayer = (D2UnitStrc*)sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer)
        return;
    D2ActiveRoomStrc* const pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom)
        return;
    D2RoomStrc** const ppRooms = pRoom->ppRoomList;
    const unsigned int nRooms = pRoom->nNumRooms;
    for (unsigned int i = 0; i < nRooms; ++i)
    {
        D2UnitStrc* pUnit = ROOM_GetFirstUnit(ppRooms[i]);
        while (pUnit)
        {
            if (UNITS_GetType(pUnit) == 1 && STATES_CheckState(pUnit, 63))
                sub_00000001400CB3B0(pUnit, 0);
            pUnit = pUnit->pRoomNext;
        }
    }
}
