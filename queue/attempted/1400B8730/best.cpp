// Follows the player: once they have moved far enough, plays the area's sound set for the rooms around that share it.
#include "D2Assert.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct D2UnitStrc;
struct Unit;
struct Record_1402E6240;
struct Level_1400B8730
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct DrlgRoom_1400B8730
{
    char unk0x00[0x90];
    Level_1400B8730* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRooms;             // 0x00
    char unk0x08[0x10];
    DrlgRoom_1400B8730* pDrlgRoom;          // 0x18
    char unk0x20[0x20];
    unsigned int nRooms;                           // 0x40
};
struct Path_1400B8730
{
    char unk0x00[0x8];
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};
struct StaticPath_1400B8730
{
    void* p00;                              // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};
struct Player_1400B8730
{
    int dwUnitType;                         // 0x000
    char unk0x004[0x34];
    union
    {
        Path_1400B8730* pPath;              // 0x038
        StaticPath_1400B8730* pStaticPath;  // 0x038
    };
    char unk0x040[0x17D];
    unsigned char tableIndex;               // 0x1BD
};
struct LevelRecord_1400B8730
{
    char unk0x00[0x8];
    int nSet;                               // 0x08
};
struct Set_1400B7610;
extern volatile bool g_0000000141E28F1A;   // 0x0000000141E28F1A
extern int g_0000000141ECE440;   // 0x0000000141ECE440
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern int g_0000000141F684E8;   // 0x0000000141F684E8
extern int g_0000000141F684EC;   // 0x0000000141F684EC
extern int g_0000000141F684F0;   // 0x0000000141F684F0
extern int g_0000000141F684F4;   // 0x0000000141F684F4
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
Record_1402E6240* sub_00000001402A06A0(unsigned char nVersion, int nId);   // 0x00000001402A06A0
Set_1400B7610* sub_00000001400B7610(int nSet);   // 0x00000001400B7610
void sub_00000001400B7F70(unsigned char nVersion, D2ActiveRoomStrc* pRoom, int n3, Set_1400B7610* pSet);   // 0x00000001400B7F70

static __forceinline unsigned char GetVersion(Player_1400B8730* pUnit)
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

// 0x00000001400B8730
void sub_00000001400B8730()
{
    if (g_0000000141E28F1A)
        return;
    if (g_0000000141ECE440)
    {
        --g_0000000141ECE440;
        return;
    }
    Player_1400B8730* pPlayer = (Player_1400B8730*)sub_0000000140073B10(g_PlayerIndex);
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
    Path_1400B8730* pPath = pPlayer->pPath;
    g_0000000141F684E8 = pPath->nX;
    g_0000000141F684F4 = pPath->nY;
    if (GetDistance(g_0000000141F684F0 - g_0000000141F684E8, g_0000000141F684EC - g_0000000141F684F4) < 80)
        return;
    g_0000000141F684F0 = g_0000000141F684E8;
    g_0000000141F684EC = g_0000000141F684F4;
    D2UnitStrc* pUnit = (D2UnitStrc*)sub_0000000140073B10(g_PlayerIndex);
    if (!pUnit)
        return;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return;
    D2ActiveRoomStrc** ppRooms = pRoom->ppRooms;
    const unsigned int nRooms = pRoom->nRooms;
    const int nSet = ((LevelRecord_1400B8730*)sub_00000001402A06A0(nVersion, pRoom->pDrlgRoom->pLevel->nLevelId))->nSet;
    Set_1400B7610* pSet = sub_00000001400B7610(nSet);
    for (unsigned int i = 0; i < nRooms; ++i)
    {
        if (nSet == ((LevelRecord_1400B8730*)sub_00000001402A06A0(nVersion, GetLevelId(ppRooms[i])))->nSet)
            sub_00000001400B7F70(nVersion, ppRooms[i], 0, pSet);
    }
}
