// UNITS_StoreOwner (Codex00621CE0; D2MOO Units.cpp), with retail version-aware list cleanup.
typedef unsigned char uint8_t;
struct Record_1400DD5D0 { char aData[0x144]; };
struct StatRecord; // Same table-record object; older callers use this opaque name.
Record_1400DD5D0* sub_00000001400DD5D0(uint8_t,int); // 0x00000001400DD5D0
struct StatList { char pad00[0x1c]; int nFlags; int nState; char pad24[0x44]; StatList* pNext; };
struct StatListEx { char pad00[0x1c]; int nFlags; char pad20[0x70]; StatList* pFirst; StatList* pLast; };
struct Unit { int nType; char pad04[0x84]; StatListEx* pStatList; char pad90[0x58];unsigned ownerType;unsigned ownerId;char padF0[0x38];unsigned flags;char pad12C[0x91]; uint8_t nVersion; };
int sub_000000014020BB70(StatList*,int,StatRecord*); // 0x000000014020BB70
inline StatList* FindState(StatListEx* ex,int state){
 for(auto p=ex->pFirst;p;p=p->pNext)if(p->nState==state)return p;
 for(auto p=ex->pLast;p;p=p->pNext)if(p->nState==state)return p;
 return nullptr;
}
inline StatList* UnitState(Unit* p,int state){if(p->pStatList&&p->pStatList->nFlags<0)return FindState(p->pStatList,state);return nullptr;}
inline int GetUnitType(Unit* p){if(!p)return 6;return p->nType;}
void sub_0000000140239F90(Unit*,int,unsigned); // 0x0000000140239F90
struct D2UnitStrc;
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0
void sub_000000014020D2B0(unsigned char,void*); // 0x000000014020D2B0
struct List;
void STATLIST_FreeStatList(unsigned char v,List*self);   // 0x000000014020D610
#include "D2Assert.h"
inline void ClearOwner(Unit* p){if(p){p->ownerType=0;p->ownerId=0;}}
struct Owner {int type;int pad04;unsigned id;};
// 0x000000014023A1B0
void sub_000000014023A1B0(Unit* p,Owner* owner){
 if(owner){sub_0000000140239F90(p,owner->type,owner->id);return;}
 if(p){ClearOwner(p);if(p->pStatList){sub_00000001402554A0((D2UnitStrc*)p, 98, 0);auto list=UnitState(p,98);if(list){sub_000000014020D2B0(p->nVersion,list);if(list->nFlags>=0)STATLIST_FreeStatList(p->nVersion, reinterpret_cast<List*>(list));}}p->flags&=~0x400;}
}
