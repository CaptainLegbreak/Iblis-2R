#include "D2Assert.h"
struct Game;struct Unit;struct StatList;struct StatRecord;struct Record{char data[0x144];};
struct Path{char gap0[0x34];int count;char gap38[0x10];unsigned flags;char gap4c[4];int type,previous;char gap58[0x48];int velocity,previousVelocity;char gapA8[0x14];unsigned char distance;char gapBD[7];int direction;};
struct Skills{char gap0[0x18];void*used;};
struct Unit{int type,classId,id,mode;char gap10[0x28];Path*path;char gap40[0x48];StatList*stats;char gap90[0x70];Skills*skills;char gap108[0x24];int owner;char gap130[0x8D];unsigned char version;};
struct Level{char gap[0x1F8];int id;};struct RoomEx{char gap[0x90];Level*level;};struct Room{char gap[0x18];RoomEx*ex;};
Record*sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
// iblis: differs equivalent actual ItemStatCost record pointer identity; consumed as opaque stat metadata.
int GetTotal(StatList*,int,StatRecord*); // 0x000000014020BB70
void sub_0000000140224420(Path*,Unit*,int,int); // 0x0000000140224420
Room*UNITS_GetRoom(Unit*); // 0x0000000140237CA0
// iblis: differs equivalent actual Unit/Room identities, partial source-local layouts.
void sub_000000014032D230(Game*,Unit*,int); // 0x000000014032D230
// iblis: differs equivalent actual Game/Unit identities, source-known SetCombatMode API.
void sub_000000014032D9E0(Game*,Unit*); // 0x000000014032D9E0
void sub_000000014032E1B0(Game*,Unit*); // 0x000000014032E1B0
// Complete primary PLRMODE_StartMovement supplies ordinary recurring-mode event role; opaque, no helper body/clobber claim.
void sub_0000000140334610(Game*,Unit*,int,int,int); // 0x0000000140334610
// iblis: differs physical full five incoming source formals of PLRMODE_StartXY_Neutral; actual body ignores XY.
inline Path*DynamicPath(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int Stamina(Unit*u){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto record=sub_00000001400DD5D0(u->version,10);if(!record)return 0;return GetTotal(list,10<<16,reinterpret_cast<StatRecord*>(record));}
inline int Town(Room*r){if(!r)return 0;switch(r->ex->level->id){case 1:case 40:case 75:case 103:case 109:return 1;default:return 0;}}
// Actual PATH_SetType constant8 expansion; source gaPathTypeFlags[8]=0x1E600, direction0.
inline void Knockback(Path*p){if(!(p->flags&0x4000))p->previous=p->type;if(!(p->flags&0x10000))p->previousVelocity=p->velocity;p->type=8;p->flags=0x1E600|(p->flags&0xFFF800FFu);p->direction=0;D2_ASSERT(p->previous!=11);D2_ASSERT(p->previous!=8);}
inline void ClearSkill(Unit*u){D2_ASSERT(u);if(u->skills)u->skills->used=nullptr;u->owner=-1;}
// non-original: distribute the nullable town predicate into equivalent explicit mode-selection branches.
// Positively identified by primary PlrModes.cpp597, source-known StartID/XY callers and validated player start table.
// Modern split: PATH_ResetToPreviousType occurs in caller (StartID current38028B); do not duplicate it here.
// 0x00000001403346E0
void sub_00000001403346E0(Game*game,Unit*unit,int mode){D2_ASSERT(game);Path*path=DynamicPath(unit);switch(mode){case 3:if(Stamina(unit))break;case 2:case 6:{auto room=UNITS_GetRoom(unit);if(room){if(Town(room))mode=6;else mode=2;}else mode=2;}break;case 19:Knockback(path);path->distance=5;break;}sub_0000000140224420(path,unit,0,1);ClearSkill(unit);if(!path->count)sub_0000000140334610(game,unit,1,0,0);else{sub_000000014032D230(game,unit,mode);sub_000000014032D9E0(game,unit);sub_000000014032E1B0(game,unit);}}

