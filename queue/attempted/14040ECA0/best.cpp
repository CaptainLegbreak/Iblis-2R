// iblis: std:c++17
// Puts the town portal's waypoint object (class 318) next to a unit, one tile up and two to the left, or straight across
// when that is taken, and remembers it.
#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct Game;
struct Room;
struct Coords_14040ECA0
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct DynamicPath_14040ECA0
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct StaticPath_14040ECA0
{
    char unk0x00[0x10];
    Coords_14040ECA0 tPos;                  // 0x10
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x004[0x34];
    union
    {
        DynamicPath_14040ECA0* pDynamicPath;   // 0x038
        StaticPath_14040ECA0* pStaticPath;     // 0x038
    };
};
struct Object_14040ECA0
{
    char unk0x000[0x8];
    int nUnitId;                            // 0x008
    char unk0x00C[0x118];
    unsigned int flags;                     // 0x124
};
struct Quest_14040ECA0
{
    char unk0x00[0x8];
    Game* pGame;                            // 0x08
    char unk0x10[0x22];
    bool b32;                               // 0x32
    char unk0x33[0x2];
    bool bPlaced;                           // 0x35
    char unk0x36[0xE];
    int nX;                                 // 0x44
    int nY;                                 // 0x48
    char unk0x4C[0x10];
    int nObjectId;                          // 0x5C
    char unk0x60[0x4];
    short n64;                              // 0x64
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void* AllocUnit(int p0, int p1, int p2, int p3, Game* p4, Room* p5, unsigned short p6, int p7, int p8, void* p9);   // 0x00000001403767C0
// iblis: differs the same object under the type this unit uses

struct Pos_14040ECA0 { int nX; int nY; int nY2; };
static __forceinline Pos_14040ECA0 GetPos(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    Pos_14040ECA0 r;
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
    {
        volatile Coords_14040ECA0 tPos;
        const unsigned long long nBoth = *(const unsigned long long*)&pUnit->pStaticPath->tPos;
        *(volatile unsigned long long*)&tPos = nBoth;
        r.nX = (int)nBoth;
        r.nY2 = (int)(nBoth >> 32);
        r.nY = tPos.nY;
        break;
    }
    default:
        if (pUnit->pDynamicPath)
        {
            r.nY = pUnit->pDynamicPath->wPosY;
            r.nX = pUnit->pDynamicPath->wPosX;
            r.nY2 = r.nY;
        }
        else
        {
            r.nY = 0;
            r.nX = 0;
            r.nY2 = 0;
        }
        break;
    }
    return r;
}

// 0x000000014040ECA0
void sub_000000014040ECA0(Quest_14040ECA0* pQuest, D2UnitStrc* pUnit)
{ Quest_14040ECA0* l_pQuest = pQuest;
    const Pos_14040ECA0 tPos = GetPos(pUnit);
    if (l_pQuest->b32 || l_pQuest->bPlaced)
        return;
    l_pQuest->nX = tPos.nX - 2;
    l_pQuest->nY = tPos.nY2 - 1;
    l_pQuest->n64 = 0;
    Object_14040ECA0* pObject = (Object_14040ECA0*)AllocUnit(2, 318, l_pQuest->nX, l_pQuest->nY, l_pQuest->pGame, (Room*)UNITS_GetRoom(pUnit), 1, 0, 0, nullptr);
    if (!pObject)
    {
        l_pQuest->nY = tPos.nY;
        pObject = (Object_14040ECA0*)AllocUnit(2, 318, l_pQuest->nX, l_pQuest->nY, l_pQuest->pGame, (Room*)UNITS_GetRoom(pUnit), 1, 0, 0, nullptr);
    }
    if (pObject)
    {
        pObject->flags |= 0x3000000;
        l_pQuest->bPlaced = true;
        l_pQuest->nObjectId = pObject->nUnitId;
    }
}
