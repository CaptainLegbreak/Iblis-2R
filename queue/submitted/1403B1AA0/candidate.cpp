#include "D2Assert.h"
// Complete SKILLS_StartSkill, supplied Skills.cpp3589..3654, with complete observed local wrappers.
struct D2GameStrc{char gap[0x170];unsigned frame;};
struct D2UnitStrc;struct Record_1401B7560;
struct Skill{Record_1401B7560*record;};struct SkillList{char gap[0x18];Skill*used;};
struct EventNode{unsigned char type;char gap01[0x17];int param;char gap1C[0x1C];EventNode*next;};
struct D2UnitStrc{int type,cls,id,mode;char gap10[0xF0];SkillList*skills;char gap108[0x24];int castId;char gap130[0x18];EventNode*events;};
struct Record_1401B7560{char gap[0x24];unsigned char flags[5];char gap29[0x23];short start;char gap4E[0x1E3];unsigned char sight;};
struct Level{char gap[0x1F8];int id;};struct RoomEx{char gap[0x90];Level*level;};struct D2ActiveRoomStrc{char gap[0x18];RoomEx*roomEx;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
void STATLIST_SetUnitStat(D2UnitStrc*,int,int,unsigned short); // 0x0000000140254410
D2ActiveRoomStrc*UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
int SKILLS_TestLineToUnit(int,int,D2UnitStrc*,unsigned int); // 0x00000001402948B0
struct Game_140335020;struct Unit_140335020;
void sub_0000000140335020(Game_140335020*,Unit_140335020*); // 0x0000000140335020
int sub_000000014037FCD0(D2GameStrc*,D2UnitStrc*,int,int,int); // 0x000000014037FCD0
void sub_000000014037FE90(D2GameStrc*,D2UnitStrc*,int,int,int); // 0x000000014037FE90
// iblis: differs full primary PLRMODE_StartXY_Neutral and validated player-start chart prove FIVE actual source formals; existing matched body ignores XY. All five source inputs retained, no helper rework.
struct Arg2_1403AE7F0;
int SKILLS_ConsumeSkillMana(void*,Arg2_1403AE7F0*,int,int); // 0x00000001403AE7F0
int SKILLS_HasManaOrChargesForUsedSkill(D2UnitStrc*); // 0x00000001403AEA20
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc*,D2UnitStrc*,int*,int*); // 0x00000001403B4750
using SkillStartFunc=int(*)(D2GameStrc*,D2UnitStrc*,int,int);
extern SkillStartFunc gpfnSkillSrvStartFunctions[91]; // 0x000000014164C710
// Known source dispatch object/4-input interface; no callback bodies or initializer contents reconstructed.
__forceinline unsigned char GameVersion(D2GameStrc*g){return *(reinterpret_cast<unsigned char*>(g)+0x106);}
__forceinline int DUNGEON_IsRoomInTown(D2ActiveRoomStrc*r){if(!r)return 0;switch(r->roomEx->level->id){case 1:case 40:case 75:case 103:case 109:return 1;default:return 0;}}
__forceinline void UNITS_SetUsedSkill(D2UnitStrc*u){D2_ASSERT(u);if(u->skills)u->skills->used=nullptr;u->castId=-1;}
// Full source-role modern ChangeMode wrapper corroborated independently by exact30E7E0.
__forceinline void Neutral(D2GameStrc*g,D2UnitStrc*u){D2_ASSERT(g);if(!sub_000000014037FCD0(g,u,5,0,1)){
 switch(u->mode){case 13:if(!u->skills||!u->skills->used||!u->skills->used->record||!(u->skills->used->record->flags[0]&0x10))break;
 case 4:case 9:case 19:STATLIST_SetUnitStat(u,183,g->frame,0);break;}
 sub_000000014037FE90(g,u,5,0,0);
}}
__forceinline void DeletePeriodic(D2GameStrc*g,D2UnitStrc*u,int id){for(auto event=u->events;event;){auto next=event->next;if(event->type==8&&(!id||event->param==id))sub_0000000140335020(reinterpret_cast<Game_140335020*>(g),reinterpret_cast<Unit_140335020*>(event));event=next;}}
// 0x00000001403B1AA0
int SKILLS_StartSkill(D2GameStrc*g,D2UnitStrc*u,int id,int level,int skipMana){
 if(!g||!u||!UNITS_GetRoom(u))return 0;
 auto record=sub_000000014006CD90(GameVersion(g),id);if(!record)return 0;
 if(!skipMana&&!SKILLS_HasManaOrChargesForUsedSkill(u))return 0;
 if(!(record->flags[1]&1)){auto room=UNITS_GetRoom(u);if(!room||DUNGEON_IsRoomInTown(room)){UNITS_SetUsedSkill(u);if(u->type==0)Neutral(g,u);return 0;}}
 int x,y;
 if(record->sight&&D2GAME_GetXAndYFromTargetUnit(g,u,&x,&y)){
  int mask;switch(record->sight){case 1:mask=4;break;case 2:mask=0x1C09;break;case 3:mask=0x180;break;case 4:mask=0x804;break;case 5:mask=0x805;break;default:return 0;}
  if(!SKILLS_TestLineToUnit(x,y,u,mask))return 0;
 }
 if(record->start<0||record->start>=91)return 0;
 auto start=gpfnSkillSrvStartFunctions[record->start];int result;
 if(!start)result=1;
 else{result=start(g,u,id,level);if(result&&!(record->flags[4]&0x20)&&!skipMana)SKILLS_ConsumeSkillMana(g,reinterpret_cast<Arg2_1403AE7F0*>(u),id,level);}
 // Actual modern event-filter argument is this skill ID, not the old primary literal0.
 if(result&&(record->flags[0]&0x40))DeletePeriodic(g,u,id);
 return result;
}
