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
struct Unit_14027D6D0;void* sub_000000014027D6D0(Unit_14027D6D0*); // 0x000000014027D6D0
struct TradeSnapshot{char pad[0x18];Record*data;unsigned long long size;};struct OwnerHolder{void*ptr;void*Get()const{return ptr;}};
inline void* Owner(D2UnitStrc*unit){D2_ASSERT(unit->dwUnitType==4);auto data=unit->item;if(!data)return nullptr;auto holder=reinterpret_cast<OwnerHolder*>(reinterpret_cast<char*>(data)+0xa0);if(holder)return holder->ptr;return nullptr;}
// 0x000000014041D9A0
bool sub_000000014041D9A0(D2GameStrc*game,Unit_14027D6D0*player,void*,TradeSnapshot*snapshot){for(auto first=snapshot->data,end=first+snapshot->size;first!=end;++first){auto unit=Find(game,first->id);if(!unit)return false;if(ItemFlag(unit)&&((unit->item->flags^first->flags)&0x15004b10))return false;
// Non-original DWORD representation equality preserves the observed comparison operand order.
if(std::memcmp(&unit->dwClassId,&first->classId,sizeof(unsigned))!=0)return false;if(Owner(unit)!=sub_000000014027D6D0(player))return false;}return true;}
}
