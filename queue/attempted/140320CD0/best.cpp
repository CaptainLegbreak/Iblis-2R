// 0x0000000140320CD0  spawn at the given point in the unit's room, with the version's level offset added
#include "D2Assert.h"
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2DataTablesStrc
{
    char unk0x000[0xF98];
    int nF98;                               // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_0000000141D259C0[4];   // 0x0000000141D259C0

struct Game
{
    char pad000[0x106];
    unsigned char nVersion;                 // 0x106
};
struct Coords_140320CD0
{
    int nX;
    int nY;
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
D2ActiveRoomStrc* sub_0000000140255D60(D2ActiveRoomStrc* p, int x, int y);   // 0x0000000140255D60
D2UnitStrc* sub_00000001403154C0(Game*, D2ActiveRoomStrc*, int, int, int, int, short);   // 0x00000001403154C0

// 0x0000000140320CD0
D2UnitStrc* sub_0000000140320CD0(Game* pGame, D2UnitStrc* pUnit, Coords_140320CD0* pCoords, int, int nLevel)
{
    unsigned char nVersion = pGame->nVersion;
    D2_ASSERT((unsigned char)(nVersion - 1) <= 2);
    int nX = pCoords->nX;
    int nY = pCoords->nY;
    int nValue = nLevel + g_0000000141D259C0[nVersion].pDataTables->nF98;
    D2ActiveRoomStrc* pRoom = sub_0000000140255D60(UNITS_GetRoom(pUnit), nX, nY);
    if (!pRoom)
        return 0;
    return sub_00000001403154C0(pGame, pRoom, nValue, pCoords->nX, pCoords->nY, 1, 0);
}
