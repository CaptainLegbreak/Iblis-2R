// Skill-event table ordinal23; ordinary life-return role from full supported SkillNec.cpp2637.
// Retail factors the old full effect into an opaque shared core; this wrapper preserves its exact observed argument flow.
#include "D2Assert.h"
struct Game{char gap[0x106];unsigned char version;};struct StatList;struct StatRecord;struct Record_1400F94C0;struct Object_1402019A0;
struct AiControl{char gap[0x60];Game*game;int ownerId,ownerType;};
struct MonsterData{char gap[0x38];AiControl*control;};
struct D2UnitStrc{int type,classId;char gap8[8];MonsterData*data;char gap18[0x70];StatList*stats;char gap90[0x12d];unsigned char version;};
struct Damage{char gap[0x18];int physical;};
struct Record_1401B7560{char gap[0x194];int calc1,calc2;char tail[0x2ec-0x19c];};
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs Complete supported6CD90 source returns this 0x2EC skill record; old void-pointer declarations are opaque physical return views.
D2UnitStrc* sub_00000001403772D0(Game*,int,int); // 0x1403772D0
// iblis: differs Typed ordinary game/unit prefixes preserve the complete submitted lookup's real pointer ABI.
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int GetTotal(StatList*,int,StatRecord*); // 0x140250F10
// Ordinary opaque healing-on-damage core, all seven slots explicitly observed; no body/clobber knowledge asserted.
int sub_00000001404605D0(Game*,D2UnitStrc*,D2UnitStrc*,int,int,int,int); // 0x1404605D0
inline int Stat(D2UnitStrc*u,int id,unsigned short layer){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto r=sub_00000001400F94C0(u->version,id);if(!r)return 0;return GetTotal(list,(id<<16)+layer,reinterpret_cast<StatRecord*>(r));}
// Complete real AIGENERAL_GetMinionOwner/AiControl access from primary AiGeneral.cpp509, current proved offsets.
// Exact primary AiGeneral.cpp60/68/509 accessors, keeping the nullable type boundary.
static inline int UnitType(D2UnitStrc*u){if(!u)return 6;return u->type;}
static __forceinline AiControl* Ai(D2UnitStrc*u){if(!u||UnitType(u)!=1)return nullptr;if(!u->data)return nullptr;return u->data->control;}
inline D2UnitStrc* Owner(D2UnitStrc*u){const int type=u?u->type:6;if(type!=1)return nullptr;auto ai=Ai(u);if(!ai)return nullptr;if(!ai->game)return nullptr;return sub_00000001403772D0(ai->game,ai->ownerType,ai->ownerId);}
// 0x1404615C0
int sub_00000001404615C0(Game*game,int event,D2UnitStrc*attacker,D2UnitStrc*target,Damage*damage,int skillId,int level){
 if(!attacker||!target||!damage)return 0;
 auto record=sub_000000014006CD90(game->version,skillId);if(!record)return 0;
 auto owner=Owner(attacker);auto formulaActor=owner?owner:attacker;
 // Non-original opaque owner view conversion retains the exact canonical five-slot formula API.
 int first=sub_00000001402C1610(game->version,reinterpret_cast<Object_1402019A0*>(formulaActor),record->calc1,skillId,level);
 int second=sub_00000001402C1610(game->version,reinterpret_cast<Object_1402019A0*>(formulaActor),record->calc2,skillId,level);
 int hitpoints=Stat(target,6,0);
 // Non-original physical return projection: retail consumes only the core result's low byte before normalizing it.
 return static_cast<unsigned char>(sub_00000001404605D0(game,attacker,target,damage->physical,first,second,hitpoints))!=0;
}
