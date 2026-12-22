#include "D2Assert.h"

struct Entry_14023D330;
struct Item { char pad[0x10]; Entry_14023D330* pFirstEntry; char pad18[0x1B8 - 0x18]; Item* pNext; char pad2[0x1F8 - 0x1C0]; int nId; };
struct Owner { char pad[0x868]; Item* pFirst; };
struct Holder_14023D330 { char pad[0x70]; Owner* pOwner; };
Item* sub_0000000140258560(unsigned char a, Owner* o, int nId);   // 0x0000000140258560
// iblis: differs this unit passes the version byte it got through as the first argument

inline Item* FindItem_14023C850(unsigned char a, Owner* o, int nId)
{
    for (Item* p = o->pFirst; p; p = p->pNext)
        if (p->nId == nId)
            return p;
    return sub_0000000140258560(a, o, nId);
}

struct D2DrlgStrc;
struct D2DrlgLevelStrc;
struct D2DrlgRoomStrc;
D2DrlgRoomStrc* sub_0000000140259190(unsigned char version, int x, int y, D2DrlgStrc* d, D2DrlgRoomStrc* hint, D2DrlgLevelStrc* pLevel);   // 0x0000000140259190
struct Counter_1402C9370;
void sub_00000001402C9370(unsigned char nOwner, Counter_1402C9370* pCounter, unsigned char nIndex);   // 0x00000001402C9370

struct RoomEx_14023C850
{
    char pad00[0x90];
    Item* pLevel;                           // 0x90
};
struct Room_14023C850
{
    char pad00[0x18];
    RoomEx_14023C850* pRoomEx;              // 0x18
};
struct RoomInfo_14023C850
{
    char pad00[0x2A];
    unsigned short nLoaded;                 // 0x2A
};

// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param2_14023C850 { int value; };
// Finds (or creates) the level by id, looks up the room at the given spot in it, starting from the hint room's own
// room when that room is in the same level, and counts a room that is not loaded yet.
// 0x000000014023C850
void sub_000000014023C850(unsigned char nVersion, Holder_14023D330* pHolder, Param2_14023C850 nLevelId_p, int nX, int nY, Room_14023C850* pHint)
{
    int nLevelId = nLevelId_p.value;
    D2_ASSERT(pHolder);
    RoomEx_14023C850* pHintRoom = pHint ? pHint->pRoomEx : nullptr;
    Owner* pDrlg = pHolder->pOwner;
    Item* pLevel = FindItem_14023C850(nVersion, pDrlg, nLevelId);
    if (pHintRoom && pHintRoom->pLevel->nId != nLevelId)
        pHintRoom = nullptr;
    RoomInfo_14023C850* pRoom = reinterpret_cast<RoomInfo_14023C850*>(sub_0000000140259190(nVersion, nX, nY,
        reinterpret_cast<D2DrlgStrc*>(pDrlg), reinterpret_cast<D2DrlgRoomStrc*>(pHintRoom), reinterpret_cast<D2DrlgLevelStrc*>(pLevel)));
    if (!pRoom->nLoaded)
        sub_00000001402C9370(nVersion, reinterpret_cast<Counter_1402C9370*>(pRoom), 1);
}
