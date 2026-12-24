// Skill-event table ordinal23; ordinary life-return role from full supported SkillNec.cpp2637.
// Retail factors the old full effect into an opaque shared core; this wrapper preserves its exact observed argument flow.
#include "D2Assert.h"
struct Game{char gap[0x106];unsigned char version;};struct StatList;struct StatRecord;struct Record_1400DD5D0;struct Object_1401B5340;
struct AiControl{char gap[0x60];Game*game;int ownerId,ownerType;};
struct MonsterData{char gap[0x30];AiControl*control;};
struct D2UnitStrc{int type,classId;char gap8[8];MonsterData*data;char gap18[0x70];StatList*stats;char gap90[0x12d];unsigned char version;};
struct Damage{char gap[0x18];int physical;};
struct Record_1401B7560{char gap[0x194];int calc1,calc2;char tail[0x2ec-0x19c];};
Record_1401B7560* sub_0000000140067390(unsigned char,int); // 0x140067390
// iblis: differs Complete supported6CD90 source returns this 0x2EC skill record; old void-pointer declarations are opaque physical return views.
D2UnitStrc* sub_000000014032BC80(Game*,int,int); // 0x14032BC80
// iblis: differs Typed ordinary game/unit prefixes preserve the complete submitted lookup's real pointer ABI.
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x14028D240
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x1400DD5D0
int GetTotal(StatList*,int,StatRecord*); // 0x14020BB70
// Ordinary opaque healing-on-damage core, all seven slots explicitly observed; no body/clobber knowledge asserted.
int sub_0000000140414E50(Game*,D2UnitStrc*,D2UnitStrc*,int,int,int,int); // 0x140414E50
inline int Stat(D2UnitStrc*u,int id,unsigned short layer){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto r=sub_00000001400DD5D0(u->version,id);if(!r)return 0;return GetTotal(list,(id<<16)+layer,reinterpret_cast<StatRecord*>(r));}
// Complete real AIGENERAL_GetMinionOwner/AiControl access from primary AiGeneral.cpp509, current proved offsets.
// Exact primary AiGeneral.cpp60/68/509 accessors, keeping the nullable type boundary.
static inline int UnitType(D2UnitStrc*u){if(!u)return 6;return u->type;}
static __forceinline AiControl* Ai(D2UnitStrc*u){if(!u||UnitType(u)!=1)return nullptr;if(!u->data)return nullptr;return u->data->control;}
inline D2UnitStrc* Owner(D2UnitStrc*u){const int type=u?u->type:6;if(type!=1)return nullptr;auto ai=Ai(u);if(!ai)return nullptr;if(!ai->game)return nullptr;return sub_000000014032BC80(ai->game,ai->ownerType,ai->ownerId);}
// 0x140415E30
int sub_0000000140415E30(Game*game,int event,D2UnitStrc*attacker,D2UnitStrc*target,Damage*damage,int skillId,int level){
 if(!attacker||!target||!damage)return 0;
 auto record=sub_0000000140067390(game->version,skillId);if(!record)return 0;
 auto owner=Owner(attacker);auto formulaActor=owner?owner:attacker;
 // Non-original opaque owner view conversion retains the exact canonical five-slot formula API.
 int first=sub_000000014028D240(game->version,reinterpret_cast<Object_1401B5340*>(formulaActor),record->calc1,skillId,level);
 int second=sub_000000014028D240(game->version,reinterpret_cast<Object_1401B5340*>(formulaActor),record->calc2,skillId,level);
 int hitpoints=Stat(target,6,0);
 // Non-original physical return projection: retail consumes only the core result's low byte before normalizing it.
 return static_cast<unsigned char>(sub_0000000140414E50(game,attacker,target,damage->physical,first,second,hitpoints))!=0;
}
