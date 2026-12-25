#include "D2Assert.h"
struct Settings_077F30
{
    char pad00[0x0C];
    int nFrame;                             // 0x0C
    char pad10[0x6C - 0x10];
    bool b6C;                               // 0x6C
    int n70;                                // 0x70
    int nX;                                 // 0x74
    int nY;                                 // 0x78
    int n7C;                                // 0x7C
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
struct D2UnitStrc;
struct Unit
{
    char pad000[0x1BD];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
struct Level_14006E900
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct RoomEx_140073C40
{
    char unk0x000[0x90];
    Level_14006E900* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRooms;             // 0x00
    char unk0x08[0x10];
    RoomEx_140073C40* data;                  // 0x18
    char unk0x20[0x20];
    int nRooms;                             // 0x40
    char unk0x44[0x4C];
    int nX;                                 // 0x90
    int nY;                                 // 0x94
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void sub_00000001400678E0(Unit* pUnit, int nX, int nY, int nMode);   // 0x00000001400678E0
struct Holder_1401F80B0;
extern Holder_1401F80B0* g_0000000141C790A8;   // 0x0000000141C790A8
void sub_00000001401F77E0(unsigned char nVersion, Holder_1401F80B0* pDrlg, int nLevel, int nX, int nY, D2ActiveRoomStrc* pRoom);   // 0x00000001401F77E0

// Puts the player where the server said and has the map take in the rooms around.
// 0x0000000140073C40
void sub_0000000140073C40()
{
    g_0000000141D22448->b6C = false;
    g_0000000141D22448->n70 = g_0000000141D22448->nFrame;
    g_0000000141D22448->n7C = 0;
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(pPlayer));
    D2_ASSERT(pRoom);
    D2ActiveRoomStrc** ppRooms = pRoom->ppRooms;
    const int nRooms = pRoom->nRooms;
    const int nX = g_0000000141D22448->nX;
    const int nY = g_0000000141D22448->nY;
    sub_00000001400678E0(sub_000000014006B290(g_PlayerIndex), nX, nY, 1);
    for (unsigned int i = 0; i < static_cast<unsigned int>(nRooms); ++i)
    {
        D2ActiveRoomStrc* pNear = ppRooms[i];
        if (pNear)
            sub_00000001401F77E0(!pPlayer ? 0 : pPlayer->nItemsTxtVersion, g_0000000141C790A8, pNear->data->pLevel->nLevelId, pNear->nX, pNear->nY, pNear);
    }
}
