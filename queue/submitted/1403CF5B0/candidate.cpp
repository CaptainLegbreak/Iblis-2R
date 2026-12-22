#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p00[0x2230];
    D2UnitStrc* pPlayerList[128];          // 0x2230
    D2UnitStrc* pMonsterList[128];         // 0x2630
    D2UnitStrc* pObjectList[128];          // 0x2A30
    D2UnitStrc* pItemList[128];            // 0x2E30
    D2UnitStrc* pMissileList[128];         // 0x3230
};
struct D2ActiveRoomStrc;
struct D2StatListStrc
{
    char p00[0x1C];
    int nFlags;                             // 0x1C
};
struct Tables_1403CF5B0
{
    char p00[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    Tables_1403CF5B0* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
struct ModeChange
{
    int nMode;                              // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* target;                     // 0x10
    int nX;                                 // 0x18
    int nY;                                 // 0x1C
    unsigned char nDirection;               // 0x20
    unsigned char nEvent;                   // 0x21
    unsigned short unk22;                   // 0x22
    int nVelocity;                          // 0x24
    unsigned char nDistance;                // 0x28
    unsigned char bDone;                    // 0x29
    unsigned short unk2A;                   // 0x2A
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                        // 0x008
    char p0C[0x7C];
    D2StatListStrc* stats;                  // 0x088
    char p90[0xC8];
    D2UnitStrc* pListNext;                  // 0x158
    char p160[0x5D];
    unsigned char tableIndex;               // 0x1BD
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void SUNIT_SetUninterruptable(D2UnitStrc* pUnit, int bSetUninterruptable);   // 0x000000014037A2E0
void sub_00000001403E5120(D2UnitStrc* pUnit, int nMode, ModeChange* pChange);   // 0x00000001403E5120
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pChange, int nArg);   // 0x00000001403E4A40
void sub_000000014023CB20(D2ActiveRoomStrc* pRoom, int nUnitType, int nUnitId);   // 0x000000014023CB20
// iblis: differs its first argument is the room that UNITS_GetRoom gives back
void sub_000000014027E980(D2UnitStrc* pUnit);   // 0x000000014027E980
void sub_00000001402AA400(D2UnitStrc* pUnit);   // 0x00000001402AA400
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);

// The verified bucket lookup, kept here so the compiler sees which registers it leaves alone, as the original's
// whole-program build did.
// 0x0000000140377260
static D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->id == nUnitId)
            return pUnit;
    return nullptr;
}

__forceinline Tables_1403CF5B0* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

__forceinline unsigned int* StateBits(D2StatListStrc* pStats)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStats) + 0xB30);
}

inline int CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    default:
        return 0;
    case 0:
    case 1:
    case 3:
        if (nState < GetTables(pUnit->tableIndex)->nStates)
        {
            D2StatListStrc* pStats = pUnit->stats;
            if (pStats && pStats->nFlags < 0)
                return (StateBits(pStats)[unsigned(nState) >> 5] & (1u << (unsigned(nState) & 31))) != 0;
        }
        break;
    }
    return 0;
}

// Kills a monster outright: ends its stun (state 54), gives it its dead mode and takes it out of its room.
// 0x00000001403CF5B0
bool sub_00000001403CF5B0(D2GameStrc* pGame, unsigned int nUnitId)
{
    D2UnitStrc* pUnit = FindUnit(pGame, 1, nUnitId);
    if (!pUnit)
        return false;
    if (CheckState(pUnit, 54))
        SUNIT_SetUninterruptable(pUnit, 0);
    if (UNITS_GetRoom(pUnit))
    {
        ModeChange tChange;
        sub_00000001403E5120(pUnit, 12, &tChange);
        sub_00000001403E4A40(pGame, &tChange, 1);
        sub_000000014023CB20(UNITS_GetRoom(pUnit), 1, nUnitId);
        sub_000000014027E980(pUnit);
        sub_00000001402AA400(pUnit);
    }
    return true;
}
