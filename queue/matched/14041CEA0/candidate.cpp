#include <cstring>
#include "D2Assert.h"
// Actual verified hash-bucket helper; internal noinline linkage exposes preserved registers. Compared independently if target matches.
namespace {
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

struct ItemData{char pad[0x18];unsigned flags;};
struct D2UnitStrc{int dwUnitType;unsigned dwClassId,dwUnitId;char padC[4];ItemData*item;char pad18[0x140];D2UnitStrc*nextBucket;};
struct GameHolder{D2GameStrc*game;};struct Context{GameHolder*holder;};struct Record{unsigned id,classId,flags,reserved;};struct Array{Record*data;unsigned long long size;};
inline D2UnitStrc* Find(D2GameStrc*game,unsigned id){D2_ASSERT(game);auto list=sub_0000000140377260(4,game,id);if(list){for(auto unit=*list;unit;unit=unit->nextBucket)if(unit->dwUnitId==id)return unit;}return nullptr;}
inline unsigned ItemFlag(D2UnitStrc*unit){if(unit->dwUnitType==4&&unit->item)return unit->item->flags&0x10;return 0;}
// 0x000000014041CEA0
bool sub_000000014041CEA0(Context*context,Array*array){auto first=array->data;auto end=first+array->size;if(first!=end){auto game=context->holder->game;do{auto unit=Find(game,first->id);if(!unit)return false;if(ItemFlag(unit)&&((unit->item->flags^first->flags)&0x15004b10))return false;// non-original: DWORD representation equality models the observed comparison operand order.
if(std::memcmp(&unit->dwClassId,&first->classId,sizeof(unsigned))!=0)return false;++first;}while(first!=end);}return true;}
}
