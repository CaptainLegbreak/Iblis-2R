#include "D2Assert.h"
// Returns the head of the unit hash bucket for a unit type and GUID (128 buckets per type), or null for an unknown
// type. The game keeps the lists in the order players, monsters, objects, items, missiles.
struct D2UnitStrc;
struct D2GameStrc
{
    char _unk0x00[0x2230];
    D2UnitStrc* pPlayerList[128];       // 0x2230
    D2UnitStrc* pMonsterList[128];      // 0x2630
    D2UnitStrc* pObjectList[128];       // 0x2A30
    D2UnitStrc* pItemList[128];         // 0x2E30
    D2UnitStrc* pMissileList[128];      // 0x3230
};

__declspec(noinline)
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

struct D2UnitStrc{int type;int cls;int id;char p[0x14C];D2UnitStrc* next;};
struct Level38F2E0{char p[0x1F8];int id;};struct RoomEx38F2E0{char p[0x90];Level38F2E0* level;};struct D2ActiveRoomStrc{char p[0x18];RoomEx38F2E0* extra;};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
int sub_000000014030FD90(D2UnitStrc*); // 0x000000014030FD90
void sub_000000014030FE10(D2GameStrc*,D2UnitStrc*); // 0x000000014030FE10
// Non-original typed hash/room views and complete private generic helper, independently checked.
// 0x000000014038F2E0
int sub_000000014038F2E0(D2GameStrc* game,D2UnitStrc* player){int id=sub_000000014030FD90(player);D2_ASSERT(game);auto bucket=sub_0000000140377260(2,game,(unsigned)id);if(bucket){auto unit=*bucket;while(unit){if(unit->id==id){auto room=UNITS_GetRoom(unit);if(room&&room->extra->level->id==120)sub_000000014030FE10(game,player);return 0;}unit=unit->next;}return 0;}return 0;}
