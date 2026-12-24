// Follows the player: once they have moved far enough, plays the area's sound set for the rooms around that share it.
#include "D2Assert.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct D2UnitStrc;
struct Unit;
struct Record_14029E430;
struct Level_1400A39B0
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct DrlgRoom_1400A39B0
{
    char unk0x00[0x90];
    Level_1400A39B0* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRooms;             // 0x00
    char unk0x08[0x10];
    DrlgRoom_1400A39B0* pDrlgRoom;          // 0x18
    char unk0x20[0x20];
    unsigned int nRooms;                           // 0x40
};
struct Path_1400A39B0
{
    char unk0x00[0x8];
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};
struct StaticPath_1400A39B0
{
    void* p00;                              // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};
struct Player_1400A39B0
{
    int dwUnitType;                         // 0x000
    char unk0x004[0x34];
    union
    {
        Path_1400A39B0* pPath;              // 0x038
        StaticPath_1400A39B0* pStaticPath;  // 0x038
    };
    char unk0x040[0x17D];
    unsigned char tableIndex;               // 0x1BD
};
struct LevelRecord_1400A39B0
{
    char unk0x00[0x8];
    int nSet;                               // 0x08
};
struct Set_1400A3400;
extern volatile bool g_0000000141D39C9A;   // 0x0000000141D39C9A
extern int g_0000000141DDF168;   // 0x0000000141DDF168
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern int g_0000000141E79268;   // 0x0000000141E79268
extern int g_0000000141E7926C;   // 0x0000000141E7926C
extern int g_0000000141E79270;   // 0x0000000141E79270
extern int g_0000000141E79274;   // 0x0000000141E79274
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
Record_14029E430* sub_0000000140258950(unsigned char nVersion, int nId);   // 0x0000000140258950
Set_1400A3400* sub_00000001400A3400(int nSet);   // 0x00000001400A3400
void sub_00000001400A3880(unsigned char nVersion, D2ActiveRoomStrc* pRoom, int n3, Set_1400A3400* pSet);   // 0x00000001400A3880

static __forceinline unsigned char GetVersion(Player_1400A39B0* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}
static __forceinline int GetDistance(int nX, int nY)
{
    nX = nX < 0 ? -nX : nX;
    nY = nY < 0 ? -nY : nY;
    if (nX > nY)
        return (2 * nX + nY) / 2;
    return (2 * nY + nX) / 2;
}
static __forceinline int GetLevelId(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->pDrlgRoom->pLevel->nLevelId;
}

// 0x00000001400A39B0
void sub_00000001400A39B0()
{
    if (g_0000000141D39C9A)
        return;
    if (g_0000000141DDF168)
    {
        --g_0000000141DDF168;
        return;
    }
    Player_1400A39B0* pPlayer = (Player_1400A39B0*)sub_000000014006B290(g_PlayerIndex);
    const unsigned char nVersion = GetVersion(pPlayer);
    D2_ASSERT(pPlayer);
    switch (pPlayer->dwUnitType)
    {
    case 2:
        _ReadWriteBarrier();
        break;
    case 4:
        _ReadWriteBarrier();
        break;
    default:
        _ReadWriteBarrier();
        break;
    }
    Path_1400A39B0* pPath = pPlayer->pPath;
    g_0000000141E79268 = pPath->nX;
    g_0000000141E79274 = pPath->nY;
    if (GetDistance(g_0000000141E79270 - g_0000000141E79268, g_0000000141E7926C - g_0000000141E79274) < 80)
        return;
    g_0000000141E79270 = g_0000000141E79268;
    g_0000000141E7926C = g_0000000141E79274;
    D2UnitStrc* pUnit = (D2UnitStrc*)sub_000000014006B290(g_PlayerIndex);
    if (!pUnit)
        return;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return;
    D2ActiveRoomStrc** ppRooms = pRoom->ppRooms;
    const unsigned int nRooms = pRoom->nRooms;
    const int nSet = ((LevelRecord_1400A39B0*)sub_0000000140258950(nVersion, pRoom->pDrlgRoom->pLevel->nLevelId))->nSet;
    Set_1400A3400* pSet = sub_00000001400A3400(nSet);
    for (unsigned int i = 0; i < nRooms; ++i)
    {
        if (nSet == ((LevelRecord_1400A39B0*)sub_0000000140258950(nVersion, GetLevelId(ppRooms[i])))->nSet)
            sub_00000001400A3880(nVersion, ppRooms[i], 0, pSet);
    }
}
