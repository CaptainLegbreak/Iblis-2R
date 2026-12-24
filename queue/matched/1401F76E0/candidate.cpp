#include "D2Assert.h"

struct Entry_1401F80B0;
struct Item { char pad[0x10]; Entry_1401F80B0* pFirstEntry; char pad18[0x1B8 - 0x18]; Item* pNext; char pad2[0x1F8 - 0x1C0]; int nId; };
struct Owner { char pad[0x868]; Item* pFirst; };
struct Holder_1401F80B0 { char pad[0x70]; Owner* pOwner; };
Item* sub_0000000140211B60(unsigned char a, Owner* o, int nId);   // 0x0000000140211B60
// iblis: differs this unit passes the version byte it got through as the first argument

extern Holder_1401F80B0* g_0000000141C790A8;   // 0x0000000141C790A8

inline Item* FindItem_1401F76E0(unsigned char a, Owner* o, int nId)
{
    for (Item* p = o->pFirst; p; p = p->pNext)
        if (p->nId == nId)
            return p;
    return sub_0000000140211B60(a, o, nId);
}

struct D2DrlgStrc;
struct D2DrlgLevelStrc;
struct D2DrlgRoomStrc;
D2DrlgRoomStrc* sub_00000001402122E0(unsigned char version, int x, int y, D2DrlgStrc* d, D2DrlgRoomStrc* hint, D2DrlgLevelStrc* pLevel);   // 0x00000001402122E0
struct Counter_14027FE90;
void sub_000000014027FE90(unsigned char nOwner, Counter_14027FE90* pCounter, unsigned char nIndex);   // 0x000000014027FE90

struct RoomEx_1401F76E0
{
    char pad00[0x90];
    Item* pLevel;                           // 0x90
};
struct Room_1401F76E0
{
    char pad00[0x18];
    RoomEx_1401F76E0* pRoomEx;              // 0x18
};
struct RoomInfo_1401F76E0
{
    char pad00[0x2A];
    unsigned short nLoaded;                 // 0x2A
};

// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param2_1401F76E0 { int value; };
// Finds (or creates) the level by id, looks up the room at the given spot in it, starting from the hint room's own
// room when that room is in the same level, and counts a room that is not loaded yet.
// 0x00000001401F76E0
void sub_00000001401F76E0(unsigned char nVersion, void* pUnused, Param2_1401F76E0 nLevelId_p, int nX, int nY, Room_1401F76E0* pHint)
{
    int nLevelId = nLevelId_p.value;
    Holder_1401F80B0* pHolder = g_0000000141C790A8;
    D2_ASSERT(pHolder);
    RoomEx_1401F76E0* pHintRoom = pHint ? pHint->pRoomEx : nullptr;
    Owner* pDrlg = pHolder->pOwner;
    Item* pLevel = FindItem_1401F76E0(nVersion, pDrlg, nLevelId);
    if (pHintRoom && pHintRoom->pLevel->nId != nLevelId)
        pHintRoom = nullptr;
    RoomInfo_1401F76E0* pRoom = reinterpret_cast<RoomInfo_1401F76E0*>(sub_00000001402122E0(nVersion, nX, nY,
        reinterpret_cast<D2DrlgStrc*>(pDrlg), reinterpret_cast<D2DrlgRoomStrc*>(pHintRoom), reinterpret_cast<D2DrlgLevelStrc*>(pLevel)));
    if (!pRoom->nLoaded)
        sub_000000014027FE90(nVersion, reinterpret_cast<Counter_14027FE90*>(pRoom), 1);
}
