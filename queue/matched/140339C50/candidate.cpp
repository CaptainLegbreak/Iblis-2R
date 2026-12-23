#include "D2Assert.h"
// non-original: private linkage of the complete verified Fog leaf exposes its actual preserved registers. The retail assert still calls this real noinline helper; it is not replaced by a caller intrinsic.
extern "C" void*_ReturnAddress();
#pragma intrinsic(_ReturnAddress)
namespace Fog_339{static __declspec(noinline) const char*FOG_GetReturnAddress();}
// 0x00000001407C0760
const char*Fog_339::FOG_GetReturnAddress(){return (const char*)_ReturnAddress();}
#define FOG_GetReturnAddress() Fog_339::FOG_GetReturnAddress()
// Actual verified hash-bucket helper; internal noinline linkage exposes preserved registers. Compared independently if target matches.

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

struct D2AiControlStrc;
struct D2MonsterData_339 {char pad0[0x38];D2AiControlStrc*pAiControl;};
struct D2UnitStrc{int dwUnitType;unsigned int dwClassId;int dwUnitId,mode;D2MonsterData_339*pMonsterData;char pad18[0x140];D2UnitStrc*nextBucket;};
struct D2MinionList_339{int dwMinionGUID;D2MinionList_339*pNext;};
struct D2AiControlStrc{char pad0[0x38];unsigned short nAiFlags;char pad3A[0xa];int dwAiParam[3];char pad50[0x10];D2GameStrc*pGame;int dwOwnerGUIDEx,dwOwnerTypeEx;D2MinionList_339*pMinionList;};
// Uses the actual generic helper above, preserving its proven R8 GUID value across the call.
inline D2UnitStrc* Resolve_339(D2GameStrc* game,int type,int id){D2_ASSERT(game);D2UnitStrc** list;if(type==5)list=&game->pSpecialList;else list=sub_0000000140377260(type,game,static_cast<unsigned>(id));if(list){for(auto unit=*list;unit;unit=unit->nextBucket)if(unit->dwUnitId==id)return unit;}return nullptr;}

D2UnitStrc*sub_00000001403772D0(D2GameStrc*,int,int); // 0x00000001403772D0
// iblis: differs verified submitted definition returns the found Unit pointer; older void callers omit consumed return.
struct HeapInit_1407D0100;
HeapInit_1407D0100*sub_00000001407D0100(); // 0x00000001407D0100
// iblis: differs actual initializer return is unused; legacy callers declared void.
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct Allocator_339{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
inline int UnitType_339(D2UnitStrc*u){return u?u->dwUnitType:6;}
// Actual Codex AiGeneral.cpp GetAiControl/GetMinionOwner source; physical D2R field offsets are observed.
inline D2AiControlStrc*Control_339(D2UnitStrc*u){if(!u||u->dwUnitType!=1)return nullptr;if(!u->pMonsterData)return nullptr;return u->pMonsterData->pAiControl;}
inline D2UnitStrc*Owner_339(D2UnitStrc*u){auto control=Control_339(u);if(control&&control->pGame)return sub_00000001403772D0(control->pGame,control->dwOwnerTypeEx,control->dwOwnerGUIDEx);return nullptr;}
// D2R adds clearing low owner flags when detaching; other owner-field writes follow actual Codex/D2MOO behavior.
inline void Reset_339(D2UnitStrc*u,D2GameStrc*game){if(UnitType_339(u)==1){auto control=Control_339(u);control->nAiFlags&=0xfffcu;control->dwOwnerGUIDEx=-1;control->dwOwnerTypeEx=1;control->pGame=game;}}
inline void Free_339(D2MinionList_339*node){sub_00000001407D0100();reinterpret_cast<Allocator_339*>((char*)&allocator)->Free(node);}
// Actual Codex AiGeneral FreeMinionList shape, with observed D2R unlink-before-reset and owner-flag clearing.
// 0x0000000140339C50
void sub_0000000140339C50(D2UnitStrc*unit){auto owner=Owner_339(unit);if(UnitType_339(owner)!=1)return;auto control=Control_339(owner);auto node=control->pMinionList;D2MinionList_339*previous=nullptr;const int guid=unit->dwUnitId;auto game=control->pGame;for(;node;node=node->pNext){if(node->dwMinionGUID==guid){if(previous)previous->pNext=node->pNext;else control->pMinionList=node->pNext;auto minion=Resolve_339(game,1,node->dwMinionGUID);Reset_339(minion,game);Free_339(node);return;}previous=node;}}

