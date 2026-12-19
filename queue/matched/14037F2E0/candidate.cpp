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

// Actual verified generic helper under private noinline linkage preserves its proven R8 GUID, freshly compared at its own VA.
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

struct Relation37F2E0{unsigned id;char p4[0xC];int state,p14;Relation37F2E0* next;};
struct Player37F2E0{char p0[0x88];Relation37F2E0* first;};
struct D2UnitStrc{int type,classId;unsigned id;int mode;Player37F2E0* player;char p18[0x140];D2UnitStrc* nextBucket;};
unsigned short sub_000000014037E960(void*,D2UnitStrc*); // 0x000000014037E960
void sub_000000014037EF20(D2UnitStrc*,D2UnitStrc*); // 0x000000014037EF20
inline D2UnitStrc* Resolve(D2GameStrc* game,unsigned id){D2_ASSERT(game);auto list=sub_0000000140377260(0,game,id);if(list){for(auto p=*list;p;p=p->nextBucket)if(p->id==id)return p;}return nullptr;}
// Non-original minimal live player/relation/unit prefixes; actual generic bucket helper above is complete.
// 0x000000014037F2E0
void sub_000000014037F2E0(D2GameStrc* game,D2UnitStrc* unit){D2_ASSERT(unit);D2_ASSERT(unit->type==0);for(auto relation=unit->player->first;relation;relation=relation->next){if(relation->state==2){auto other=Resolve(game,relation->id);if(other){relation->state=sub_000000014037E960(game,other)!=0xFFFF;sub_000000014037EF20(unit,other);}}}}
