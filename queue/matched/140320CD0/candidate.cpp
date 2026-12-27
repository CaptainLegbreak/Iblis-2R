#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct D2UnitStrc;
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2DataTablesStrc
{
    char p000[0xF60];
    int nMonStatsCount;                     // 0xF60
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140255D60
D2UnitStrc* sub_00000001403154C0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nSuperUnique, int nX, int nY, int nMode, short nFlags);   // 0x00000001403154C0

// The helpers defined inline have no call here: the link inlined them.
inline D2DataTablesStrc* DATATBLS_GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int MONSTERS_GetPresetIndex(unsigned char nVersion, int nType, int nIndex)
{
    switch (nType)
    {
    case 0:
        nIndex += DATATBLS_GetTables(nVersion)->nMonStatsCount;
    case 2:
        nIndex += DATATBLS_GetTables(nVersion)->nMonStatsCount;
    }
    return nIndex;
}

// 0x0000000140320CD0
D2UnitStrc* sub_0000000140320CD0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2CoordStrc* pCoord, int nType, int nMonsterId)
{
    nType = 2;
    nMonsterId = MONSTERS_GetPresetIndex(pGame->nItemsTxtVersion, nType, nMonsterId);
    const int nY = pCoord->nY;
    const int nX = pCoord->nX;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    D2ActiveRoomStrc* pTargetRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
    if (pTargetRoom)
        return sub_00000001403154C0(pGame, pTargetRoom, nMonsterId, pCoord->nX, pCoord->nY, 1, 0);
    return nullptr;
}
