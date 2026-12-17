
## 2r-lanes0406-esk (esk), 2026-12-17 06:35:26

Original-image provenance: mandatory guarded runner/original88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c, recovered pages excluded.

Actual Codex AIGENERAL_ExecuteCallbackOnMinions, AiGeneral.cpp632 onward, with retail owning tagged virtual callback. PhysicalRDX is a pointer to actual callback storage; bit0 of word0 selects inline object or heap pointer. Destroy slot0 takes0, Invoke slot8 takes found Unit**. Only word0 observed, no complete callback extent inferred. Actual generic377260112B freshly EQUAL in all comparisons. Control/owner/helper logic follows actual Codex.

Initial physical pointer-owner guard351raw/344normalized. Eight-byte byvalue class experiment is REJECTED: despite destructor, MSVC passes its word directly inRDX, while original receives pointerRDX. Its363raw numeric closest is invalid ABI, preserved outside repo as339F30-REJECTED-wrong-byvalue-ABI363.cpp; owned best.cpp removed so it is NOT exported. Numeric history distance is therefore NOT a faithful best. No invented16/40-byte tail, copyability trait or nontrivialcopy declaration was added to force indirect ABI. Peers have no independent extent evidence.

Correct pointer-owner lifetime source with explicit inline/heap destruction and forceinline selector:376raw/369normalized, but source local minion pointer lifetime required null home stores and an extra zero nonvolatile. Scoping a fresh addressable Unit* only inside found!=null removes those unnecessary null stores and yields334raw/327normalized, private339F30-faithful-pointer327.cpp (currentcandidate). All logical callback calls/ownership operations are preserved, ordinary source has no qualifiers or barriers. Early explicit destruction before creating late guard yields409raw/402normalized, rejected. Original has separate early inline/heap destroy/free tail paths and later cleanup, permitting onlyRBX early push and deferredRSI/RDI homes; correct pointer guard merges cleanup and changes frame/register/layout. Need actual owned-callback ABI/lifetime type, not padding. Source is a labelled minimal physical model, not recovered original class.

No EQUAL. Faithful complete source follows for next agent because invalid numeric best is deliberately withheld:
```cpp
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
inline D2UnitStrc*Resolve_339(D2GameStrc*g,int id){D2_ASSERT(g);auto list=sub_0000000140377260(1,g,id);if(list){for(auto u=*list;u;u=u->nextBucket)if(u->dwUnitId==id)return u;}return nullptr;}

struct Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
struct Callback_339F30{virtual void Destroy(int);virtual void Invoke(D2UnitStrc**);};
// non-original physical owning-callback ABI view. Actual tagged word selects inline object or heap object; no unknown tail is touched.
struct CallbackValue_339F30{unsigned long long word;~CallbackValue_339F30(){if(*reinterpret_cast<const unsigned char*>(&word)&1){auto p=reinterpret_cast<Callback_339F30*>(word&~1ull);if(p){p->Destroy(0);sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));}}else{reinterpret_cast<Callback_339F30*>(this)->Destroy(0);sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));}}__forceinline Callback_339F30*Get(){if(*reinterpret_cast<const unsigned char*>(&word)&1)return reinterpret_cast<Callback_339F30*>(word&~1ull);return reinterpret_cast<Callback_339F30*>(this);}};
struct CallbackLifetime_339F30{CallbackValue_339F30*value;~CallbackLifetime_339F30(){value->~CallbackValue_339F30();}};
// Actual Codex AIGENERAL_ExecuteCallbackOnMinions; retail owns a tagged virtual callback and passes the found Unit pointer by address.
// 0x0000000140339F30
void sub_0000000140339F30(D2UnitStrc*unit,CallbackValue_339F30*callback){CallbackLifetime_339F30 lifetime{callback};auto owner=Owner_339(unit);if(!owner||owner->dwUnitType!=1)return;auto control=Control_339(owner);auto game=control->pGame;auto node=control->pMinionList;while(node){auto next=node->pNext;auto found=Resolve_339(game,node->dwMinionGUID);if(found){auto minion=found;auto target=callback->Get();target->Invoke(&minion);}node=next;}}





// non-original: explicit owning-pointer lifetime wrapper consumes the actual tagged callback once. No complete callback size, copyability or by-value ABI is asserted; only observed word0 is modeled.
```
