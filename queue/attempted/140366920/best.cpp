#include "D2Assert.h"
#include "D2R/SkillLevel.h"
// Full StartUsedSkill: primary Skills.cpp2090 and supplied modern140436480.cpp.
struct D2UnitStrc;
struct Record_1401B7560{short id;char gap2[0x22];unsigned char flags[4];char gap28[0x2A8];unsigned char itemTypeLevel;};
struct D2SkillStrc{Record_1401B7560*record;char gap8[0x30];int level,bonus,quantity,owner,charges;};
struct SkillList{char gap[0x18];D2SkillStrc*used;};
struct Client{char gap[0x6C0];int skillStartValue;};
struct PlayerData{char gap0[0xF0];Client*client;char gapF8[0x10C];int skillStartClientValue;char gap208[4];int skillStartFrame;};
struct Path{char gap[0x70];D2UnitStrc*target;};
struct D2UnitStrc{int type,cls,id,mode;PlayerData*playerData;char gap18[0x20];Path*path;char gap40[0xC0];SkillList*skills;char gap108[0x24];int castId;char gap130[0x8D];unsigned char version;};
struct D2GameStrc{char gap0[0x106];unsigned char version;char gap107[0x69];unsigned frame;};
struct Tables{char gap[0x1500];const int*pLimit_1500;};
struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x141D259C0
struct Level{char gap[0x1F8];int id;};struct RoomEx{char gap[0x90];Level*level;};struct D2ActiveRoomStrc{char gap[0x18];RoomEx*roomEx;};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x140067390
void STATLIST_SetUnitStat(D2UnitStrc*,int,int,unsigned short); // 0x14020E5D0
D2ActiveRoomStrc*UNITS_GetRoom(D2UnitStrc*); // 0x140237CA0
int sub_000000014024B130(D2UnitStrc*,D2SkillStrc*,int); // 0x14024B130
// iblis: differs full primary GetBonusSkillLevel and matched0CCF60/0D9480 prove actual Unit/Skill pointer roles. All three slots retained, opaque.
bool SKILLS_RemoveTransformStatesFromShapeshiftedUnit(D2UnitStrc*); // 0x14024E4A0
void sub_000000014032D070(D2GameStrc*,D2UnitStrc*); // 0x14032D070
int sub_000000014032E600(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int); // 0x14032E600
int sub_0000000140334450(D2GameStrc*,D2UnitStrc*,int,int,int); // 0x140334450
void sub_0000000140334610(D2GameStrc*,D2UnitStrc*,int,int,int); // 0x140334610
// iblis: differs full primary PLRMODE_StartXY_Neutral and validated chart prove five source formals; matched body ignores XY. All five retained.
int SKILLS_StartSkill(D2GameStrc*,D2UnitStrc*,int,int,int); // 0x140365D70
bool SKILLS_CheckUsedSkillTarget(D2GameStrc*,D2UnitStrc*,int); // 0x140366730
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
__forceinline int SkillLevel(D2UnitStrc*u,D2SkillStrc*s){int level=0;if(u&&s){level=s->level;if(s->owner==-1)level+=sub_000000014024B130(u,s,0);return SKILLS_CapSkillLevel(level,GetTables(u->version));}return 0;}
__forceinline D2SkillStrc*UsedSkill(D2UnitStrc*u){D2_ASSERT(u);return u->skills?u->skills->used:nullptr;}
__forceinline D2UnitStrc*Target(D2GameStrc*g,D2UnitStrc*u){sub_000000014032D070(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto path=u->path;if(!path)return nullptr;auto target=path->target;return target!=u?target:nullptr;}
__forceinline int Town(D2ActiveRoomStrc*r){if(!r)return 0;switch(r->roomEx->level->id){case 1:case 40:case 75:case 103:case 109:return 1;default:return 0;}}
__forceinline void Neutral(D2GameStrc*g,D2UnitStrc*u){D2_ASSERT(g);if(!sub_0000000140334450(g,u,5,0,1)){switch(u->mode){case 13:if(!u->skills||!u->skills->used||!u->skills->used->record||!(u->skills->used->record->flags[0]&0x10))break;case 4:case 9:case 19:STATLIST_SetUnitStat(u,183,g->frame,0);break;}sub_0000000140334610(g,u,5,0,0);}}
__forceinline void ClearUsed(D2UnitStrc*u){D2_ASSERT(u);if(u->skills)u->skills->used=nullptr;u->castId=-1;}
// 0x140366920
int SKILLS_StartUsedSkill(D2GameStrc*g,D2UnitStrc*u){
 auto skill=UsedSkill(u);if(!skill)return 0;
 const int id=skill->record->id;
 if(SKILLS_CheckUsedSkillTarget(g,u,id)){
  int level=SkillLevel(u,skill);
  if(skill->owner!=-1){level=skill->level;if(!skill->charges)return 0;}
  auto row=sub_0000000140067390(g->version,id);if(!row)return 0;
  if(row->itemTypeLevel==3)SKILLS_RemoveTransformStatesFromShapeshiftedUnit(u);
  auto target=Target(g,u);if(target&&!(row->flags[3]&4)&&sub_000000014032E600(g,u,target,id))return 0;
  if((row->flags[1]&1)||!Town(UNITS_GetRoom(u))){
   const int result=SKILLS_StartSkill(g,u,id,level,0);
   if(u->type==0){if(result){auto data=u->playerData;auto client=data->client;data->skillStartClientValue=client?client->skillStartValue:0;data->skillStartFrame=g->frame;}else Neutral(g,u);}
   return result;
  }
  ClearUsed(u);
 }
 if(u->type==0)Neutral(g,u);return 0;
}
