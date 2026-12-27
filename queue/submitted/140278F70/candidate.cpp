#include "D2Assert.h"

struct D2LevelStrc
{
    char pad000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2RoomExStrc
{
    char pad000[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char pad000[0x18];
    D2RoomExStrc* data;                     // 0x18
};
struct D2StatListExStrc
{
    char pad000[0x1C];
    int dwFlags;                            // 0x1C
    char pad020[0xAF0 - 0x20];
    unsigned int aStateBits[8];             // 0xAF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char pad004[0x88 - 0x04];
    D2StatListExStrc* stats;                // 0x088
    char pad090[0x128 - 0x90];
    unsigned int secondaryFlags;                 // 0x128
    char pad12C[0x1BD - 0x12C];
    unsigned char nVersion;                 // 0x1BD
};
struct D2DataTablesStrc
{
    char pad0000[0x298];
    int nStatesTxtRecordCount;              // 0x0298
    char pad029C[0x1468 - 0x29C];
    int nLevelsTxtRecordCount;              // 0x1468
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0

// One of the two objects that answer the question for a player.
struct Checker_140278F70
{
    virtual void Slot0();
    virtual bool Check(D2UnitStrc* pUnit);  // 0x08
};
extern Checker_140278F70* g_0000000141D26198;   // 0x0000000141D26198
extern Checker_140278F70* g_0000000141D261A8;   // 0x0000000141D261A8

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
__forceinline int STATLIST_GetStateBit(D2StatListExStrc* pStats, int nState)
{
    if (!pStats)
        return 0;
    if (pStats->dwFlags >= 0)
        return 0;
    return pStats->aStateBits[nState >> 5] & (1 << (nState & 31));
}
__forceinline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (DATATBLS_GetDataTables(pUnit->nVersion)->nStatesTxtRecordCount <= nState)
        return 0;
    return STATLIST_GetStateBit(pUnit->stats, nState);
}
inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}

inline bool SetTarget(D2UnitStrc*& pTarget, D2UnitStrc* pUnit) { pTarget = pUnit; return pTarget != nullptr; }
inline bool IsItemOrMissile(unsigned int nType) { return nType == 3 || nType == 4; }
inline bool Ask(Checker_140278F70* pChecker, D2UnitStrc* pUnit) { return pChecker ? pChecker->Check(pUnit) : false; }

__forceinline bool IsLevel(unsigned char nVersion, int nLevelId) { return nLevelId > 0 && nLevelId < DATATBLS_GetDataTables(nVersion)->nLevelsTxtRecordCount; }
__forceinline bool IsLevel2(const int nLevelId, unsigned char nVersion) { return nLevelId > 0 && nLevelId < DATATBLS_GetDataTables(nVersion)->nLevelsTxtRecordCount; }

// Whether a unit (or the owner of a missile or an item) is marked: a monster by state 189, a player by what one of two objects says.
// 0x0000000140278F70
bool sub_0000000140278F70(unsigned char nVersion, D2UnitStrc* pUnit, D2UnitStrc* pOwner)
{
    D2UnitStrc* pTarget = pUnit;
    if (!pTarget)
        return false;
    if (IsItemOrMissile(pTarget->dwUnitType))
    {
        // non-original: an empty loop, no code is left of it; it keeps this choice a branch, where plain forms give a cmova
        for (int nOnce = 1; nOnce < 2; ++nOnce) {}
        pTarget = pOwner;
        if (!pTarget)
            return false;
    }
    if (pTarget->dwUnitType == 1)
        return STATES_CheckState(pTarget, 189) != 0;
    if (pTarget->dwUnitType != 0)
        return false;
    const int nLevelId = DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pTarget));
    if (nLevelId <= 0 || nLevelId >= DATATBLS_GetDataTables(nVersion)->nLevelsTxtRecordCount)
        return false;
    if (pTarget->secondaryFlags & 0x4000000)
    {
        if (!g_0000000141D26198)
            return false;
        return g_0000000141D26198->Check(pTarget);
    }
    if (!g_0000000141D261A8)
        return false;
    return g_0000000141D261A8->Check(pTarget);
}
