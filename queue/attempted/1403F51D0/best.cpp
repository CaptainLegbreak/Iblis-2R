#include "D2Assert.h"
struct Unit;struct ActiveRoom;struct MonsterData;
struct MissileData{char p0[0xC];short skill,level;short totalFrames;char p12[2];float frame;char p18[0x30-0x18];int targetX,targetY;};
struct DynamicPath{unsigned short offsetX,x,offsetY,y;char p8[8];unsigned short targetX,targetY;char p14[0x48-0x14];unsigned flags;char p4C[0x70-0x4C];Unit*target;};
struct StaticPath{char p0[0x10];int x,y;};
struct Unit{int type,classId,id,mode;union{MissileData*missile;MonsterData*monster;};char p18[0x38-0x18];union{DynamicPath*path;StaticPath*fixed;};char p40[0xE8-0x40];int ownerType,ownerId;char pF0[0x128-0xF0];unsigned flagsEx;int castId;char p130[0x158-0x130];Unit*next;};
struct Game{char p0[0x106];unsigned char version;};
struct MissilesTxt{char p0[0x3A];short sub[3];char p40[0x5C-0x40];int param[3];};
struct Record_1400DD730;
Record_1400DD730* GetMissileRecord(unsigned char,int); // 0x1400DD730
Unit* GetServerUnit(Game*,int,int); // 0x1403772D0
// iblis: differs actual canonical Game/Unit source-supported prefix aliases.
int HandleCollision(Game*,Unit*); // 0x1403F17D0
// Primary MissMode.cpp ordinary collision/update wrapper remains opaque.
inline unsigned ClassId(Unit*u){if(!u)return ~0u;return (unsigned)u->classId;}
inline const MissilesTxt* MissileRecord(Game*g,Unit*u){return reinterpret_cast<const MissilesTxt*>(GetMissileRecord(g->version,ClassId(u)));}
inline Unit* Owner(Game*g,Unit*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return GetServerUnit(g,u->ownerType,u->ownerId);}
inline DynamicPath* Path(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int NewSubtile(DynamicPath*p){if(!p)return 0;return p->flags&8;}
inline int X(Unit*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->fixed->x;default:if(u->path)return u->path->x;return 0;}}
inline int Y(Unit*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->fixed->y;default:if(u->path)return u->path->y;return 0;}}
inline int Skill(Unit*u){if(u&&u->type==3&&u->missile)return u->missile->skill;return 0;}
inline int Level(Unit*u){if(u&&u->type==3&&u->missile)return u->missile->level;return 0;}
struct Skills{char p0[0x190];int calc[4];};
struct Record_1401B7560;
Record_1401B7560* GetSkills(unsigned char,int); // 0x14006CD90
struct Object_1402019A0;
int Evaluate(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
// non-original: current physical DWORD mask slot is explicit; primary ushort mask is safely widened, no argument is dropped.
// Physical argument order from full primary collision-check role and exact current caller flow. Full ushort mask retained.
Unit* CreateWithCollision(Game*,Unit*,int,int,int,unsigned); // 0x1403F2790
// Full primary MissMode.cpp5072, srvdo table25.
// 0x00000001403F51D0
int MISSMODE_SrvDo25_EruptionCenter(Game*g,Unit*u){auto record=MissileRecord(g,u);if(!record||!record->sub[0])return 2;int skill=Skill(u);auto skills=reinterpret_cast<const Skills*>(GetSkills(g->version,skill));if(!skills)return 2;int level=Level(u);// non-original: explicit real formula-code argument snapshots preserve its pre-owner-call evaluation.
const int calc0=skills->calc[0];int range=Evaluate(g->version,reinterpret_cast<Object_1402019A0*>(Owner(g,u)),calc0,skill,level);const int calc1=skills->calc[1];int rate=Evaluate(g->version,reinterpret_cast<Object_1402019A0*>(Owner(g,u)),calc1,skill,level);CreateWithCollision(g,u,range,rate,record->sub[0],0x45);return HandleCollision(g,u);}
