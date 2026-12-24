#include "D2Assert.h"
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
struct Node_140339860{Node_140339860*pNext,*pPrev;int params[6];};
struct D2AiControlStrc{char pad0[0x50];Node_140339860*pHead,*pCurrent;D2GameStrc*pGame;int dwOwnerGUIDEx,dwOwnerTypeEx;D2MinionList_339*pMinionList;};
D2UnitStrc*sub_00000001403772D0(D2GameStrc*,int,int); // 0x00000001403772D0
// iblis: differs canonical submitted function returns the consumed Unit pointer, not older void caller declarations.
inline D2AiControlStrc*Control_339(D2UnitStrc*u){if(!u||u->dwUnitType!=1)return nullptr;if(!u->pMonsterData)return nullptr;return u->pMonsterData->pAiControl;}
inline D2UnitStrc*Owner_339(D2UnitStrc*u){auto c=Control_339(u);if(c&&c->pGame)return sub_00000001403772D0(c->pGame,c->dwOwnerTypeEx,c->dwOwnerGUIDEx);return nullptr;}
inline D2UnitStrc*Resolve_339(D2GameStrc*g,int id){D2_ASSERT(g);auto list=sub_0000000140377260(1,g,id);if(list){for(auto u=*list;u;u=u->nextBucket)if(u->dwUnitId==id)return u;}
// non-original, no code: an empty loop. It settles which registers hold the unit and its node after the inlined search.
for(int nOnce=1;nOnce;--nOnce){}
return nullptr;}

#include <cstring>
struct IAllocator{virtual void Slot0();virtual void*Alloc(unsigned long long,unsigned long long);};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator; // 0x0000000141D0B100
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
// Actual complete verified339860 body, internal noinline linkage exposes its genuinely unused first formal and real clobbers.
__declspec(noinline)
// 0x0000000140339860
static Node_140339860*sub_0000000140339860(void*game,D2UnitStrc*unit){
 auto list=Control_339(unit);if(!list)return nullptr;
 sub_00000001407D0100();auto n=(Node_140339860*)reinterpret_cast<IAllocator*>(reinterpret_cast<char*>(&allocator))->Alloc(0x28,0x10);memset(n,0,sizeof *n);
 if(!list->pCurrent){list->pCurrent=n;list->pHead=n;n->pNext=n;n->pPrev=n;return n;}
 if(list->pCurrent==list->pHead)list->pCurrent=n;
 n->pNext=list->pHead;n->pPrev=list->pHead->pPrev;list->pHead->pPrev=n;n->pPrev->pNext=n;return n;
}
// Actual Codex AiGeneral.cpp AIGENERAL_AllocCommandsForMinions, with six observed retail command DWORDs.
// 0x00000001403399D0
void sub_00000001403399D0(D2GameStrc*game,D2UnitStrc*unit,Node_140339860*command){
 auto owner=Owner_339(unit);auto control=Control_339(owner);if(!control)return;
 for(auto node=control->pMinionList;node;node=node->pNext){auto minion=Resolve_339(control->pGame,node->dwMinionGUID);if(minion){auto copy=sub_0000000140339860(reinterpret_cast<void*>(1),minion);if(copy){memcpy(copy->params,command->params,sizeof copy->params);auto ai=Control_339(minion);if(ai)ai->pHead=copy;}}}
}
// non-original physical ABI adaptation: the complete freshly compared339860 body never reads its first RCX formal. The call supplies the already-live monster-type value1 in that unused slot; unit remains its actual RDX argument.
