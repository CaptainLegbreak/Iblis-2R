#include "D2Assert.h"
struct Game{char pad[0x106];unsigned char version;};
struct DynamicPath{unsigned short offX,x,offY,y;};struct StaticPath{char pad[0x10];int x,y;};
struct Unit{int type,classId,id;char padC[0x2C];union{DynamicPath* path;StaticPath* stationary;};char pad40[0xA8];int ownerType,ownerId;char padF0[0x38];unsigned flagsEx;int context;};
struct Skill{char pad[0x68];short serverMissile;char pad6A[0xFC];short overlay;char pad168[0x28];int calc[3];};
void* GetSkill(unsigned char,int); // 0x000000014006CD90
struct Tables{char pad[0x1158];void* missiles;unsigned long long missileCount;char pad1168[0x100];unsigned long long overlayCount;};
struct D2DataTablesSlotStrc{Tables* pDataTables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs source-known typed missile/overlay table prefix, actual slot ABI retained.
inline Tables* DataTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].pDataTables;}
inline int MissileCount(unsigned char v){return static_cast<int>(DataTables(v)->missileCount);}
inline int OverlayCount(unsigned char v){return static_cast<int>(DataTables(v)->overlayCount);}
// Actual CLIENTS getters (Codex D2Client/Unknown_0045AE90.cpp83/103), no unitassert; word PATH getters inlined.
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->stationary->x;default:if(u->path)return u->path->x;return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->stationary->y;default:if(u->path)return u->path->y;return 0;}}
Unit* ServerUnit(Game*,int,int); // 0x00000001403772D0
// iblis: differs equivalent game/unit prefix pointers from actual SUNIT_GetOwner source, no alternate ABI.
int Hostile(Game*,Unit*,Unit*,bool); // 0x0000000140379B10
struct Record_1400DD730{char pad[0x25];unsigned char flags;};
Record_1400DD730* MissileRecord(unsigned char,int); // 0x00000001400DD730
struct Unit_1402CAF80;
struct MissileParams{unsigned flags;Unit_1402CAF80* owner;Unit_1402CAF80* origin;Unit_1402CAF80* target;int missileId,x,y,targetX,targetY,gfx,velocity,skillId,skillLevel;char gap44[0x24];int nArg5;char gap6C[0x2C];};
Unit_1402CAF80* CreateMissile(Game*,MissileParams*); // 0x0000000140407790
inline Unit* Owner(Game*g,Unit*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return ServerUnit(g,u->ownerType,u->ownerId);}
// Primary SkillSor.cpp1402/005CAB40, exact anchored eventtable index1; retail eighthcontext goes to real missile parameter68. Source-known full152-byte missileparams from exact3AF9F0.
// 0x0000000140446FB0
int sub_0000000140446FB0(Game* game,int event,Unit* attacker,Unit*unit,void* damage,int skill,int level,int context){if(!attacker||!unit)return 0;auto owner=Owner(game,unit);if(!owner||!Hostile(game,attacker,owner,true))return 0;int useLevel=1;auto row=(const Skill*)GetSkill(game->version,skill);if(!row)return 0;int missile=row->serverMissile;if(missile<0||missile>=MissileCount(game->version))return 0;if(level>=0)useLevel=level;auto missileRow=MissileRecord(game->version,unit->classId);if(!(missileRow->flags&2))return 0;MissileParams params{};params.flags=0x20;params.owner=reinterpret_cast<Unit_1402CAF80*>(attacker);params.origin=reinterpret_cast<Unit_1402CAF80*>(attacker);params.skillId=skill;params.skillLevel=useLevel;params.nArg5=context;params.missileId=missile;params.targetX=X(owner);params.targetY=Y(owner);CreateMissile(game,&params);return 1;}
