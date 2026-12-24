#include "D2Assert.h"
// Full SKILLS_ApplyWarcryStats, supplied SkillBar.cpp390..428.
// Exact46F700 and complete current flow prove all five incoming inputs and ordinary API roles.
struct D2GameStrc;
struct D2UnitStrc{int type,cls,id,mode;char gap10[0xC8];D2GameStrc*game;};
struct D2GameStrc{char gap[0x106];unsigned char version;char gap107[0x69];unsigned frame;};
struct D2StatListStrc{char gap[0x1C];int flags,state;float expiry;};
struct Record_1401B7560{char gap[0x80];int auraLen;char gap84[0x1C];short auraState;};
struct Tables{char gap[0x2D0];int states;};
struct D2DataTablesSlotStrc{Tables*table;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
using RemoveCallback=void(*)(unsigned char,D2UnitStrc*,int,D2StatListStrc*);
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x0000000140067390
D2StatListStrc*AllocState(unsigned,unsigned,int,unsigned); // 0x000000014020D7D0
void Post(D2UnitStrc*,D2StatListStrc*,int); // 0x000000014020DFF0
D2StatListStrc*FindState(D2UnitStrc*,int); // 0x000000014020EC20
void sub_0000000140255AD0(D2StatListStrc*,RemoveCallback); // 0x0000000140255AD0
void sub_00000001402487B0(D2UnitStrc*,bool); // 0x00000001402487B0
void sub_00000001402554A0(D2UnitStrc*,int,int); // 0x00000001402554A0
void GfxState(D2UnitStrc*,int); // 0x0000000140255720
int sub_000000014028D240(unsigned char,D2UnitStrc*,int,int,int); // 0x000000014028D240
void Event(D2GameStrc*,D2UnitStrc*,int,int,D2UnitStrc*,int,int,int); // 0x00000001402EC000
void sub_0000000140318D70(D2GameStrc*,D2UnitStrc*); // 0x0000000140318D70
void SKILLS_ApplyAuraStatsToStatList(D2UnitStrc*,D2StatListStrc*,Record_1401B7560*,int,int); // 0x000000014041B5C0
void SKILLS_RemoveStateAndRefreshPassives(unsigned char,D2UnitStrc*,int,D2StatListStrc*); // 0x0000000140363150
// Canonical existing four-slot callback remains address-only; callback setter/protected expiry bodies stay opaque.
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].table;}
__forceinline void STATLIST_SetListExpireFrame(D2StatListStrc*p,int frame){if(frame>0)p->flags|=2;p->expiry=static_cast<float>(frame);}
__forceinline void SKILLS_RefreshPassivesAndPetLimits(D2UnitStrc*u){sub_00000001402487B0(u,true);if(u&&u->type==0)sub_0000000140318D70(u->game,u);}
// 0x0000000140423D60
int SKILLS_ApplyWarcryStats(D2GameStrc*g,D2UnitStrc*target,D2UnitStrc*unit,int id,int level){
 auto record=sub_0000000140067390(g->version,id);if(!record)return 0;
 if(record->auraState<0||record->auraState>=GetTables(g->version)->states)return 0;
 const int end=static_cast<int>(g->frame+static_cast<unsigned>(sub_000000014028D240(g->version,unit,record->auraLen,id,level)));
 auto list=FindState(target,record->auraState);
 if(!list){
  list=AllocState(2,end,unit?unit->type:6,unit?static_cast<unsigned>(unit->id):~0u);if(!list)return 0;
  list->state=record->auraState;
  sub_0000000140255AD0(list,SKILLS_RemoveStateAndRefreshPassives);
  Post(target,list,1);
  sub_00000001402554A0(target,record->auraState,1);
 }
 GfxState(target,record->auraState);
 STATLIST_SetListExpireFrame(list,end);
 Event(g,target,12,end,nullptr,0,0,0);
 SKILLS_ApplyAuraStatsToStatList(unit,list,record,id,level);
 SKILLS_RefreshPassivesAndPetLimits(target);
 return 1;
}
