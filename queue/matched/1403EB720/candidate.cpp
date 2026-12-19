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

struct Parent3EB720{char p[8];int id;};
struct D2UnitStrc{int type;int cls;int id;char p[0xC4];Parent3EB720* parent;char p2[0x80];D2UnitStrc* next;};
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
struct Context3EB720{D2GameStrc* game;D2UnitStrc* unit;D2UnitStrc* owner;void* data;void* unknownTail[2];};
void sub_00000001403EECE0(Context3EB720*,int); // 0x00000001403EECE0
__forceinline D2UnitStrc* FindOwner3EB720(D2GameStrc* game,int id){auto bucket=sub_0000000140377260(0,game,(unsigned)id);if(bucket){for(auto owner=*bucket;owner;owner=owner->next)if(owner->id==id)return owner;}return nullptr;}
// Non-original capture storage includes unobserved tail reservation to model native frame extent; no original context size claim.
// Non-original capture/partial unit views. Complete actual generic hash helper private noinline exposes its proved preserved GUID register.
// 0x00000001403EB720
void sub_00000001403EB720(D2GameStrc* game,D2UnitStrc* unit){Context3EB720 context;context.game=game;context.unit=unit;UNITS_GetRoom(unit);context.data=*(void**)((char*)game+0x21D0);D2_ASSERT(unit);int id=unit->parent?unit->parent->id:-1;auto owner=FindOwner3EB720(game,id);context.owner=owner;sub_00000001403EECE0(&context,0);}
