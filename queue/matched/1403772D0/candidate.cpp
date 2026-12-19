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
    D2UnitStrc* pSpecialList;         // 0x3630, proved by current caller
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

struct D2UnitStrc {char unknown00[8];int dwUnitId;char unknown0c[0x158-0xc];D2UnitStrc* nextBucket;};
// Uses the actual generic helper above, preserving its proven R8 GUID value across the call.
// 0x00000001403772D0
D2UnitStrc* sub_00000001403772D0(D2GameStrc* game,int type,int id){D2_ASSERT(game);D2UnitStrc** list;if(type==5)list=&game->pSpecialList;else list=sub_0000000140377260(type,game,static_cast<unsigned>(id));if(list){for(auto unit=*list;unit;unit=unit->nextBucket)if(unit->dwUnitId==id)return unit;}return nullptr;}
}
