#include "D2Assert.h"
struct Unit;struct ActiveRoom;struct MonsterData;
struct MissileData{char p0[0xC];short skill,level;char p10[4];float frame;char p18[0x30-0x18];int targetX,targetY;};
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
inline unsigned ClassId(Unit*u){return !u?0xFFFFFFFF:(unsigned)u->classId;}
inline const MissilesTxt* MissileRecord(Game*g,Unit*u){return reinterpret_cast<const MissilesTxt*>(GetMissileRecord(g->version,ClassId(u)));}
inline Unit* Owner(Game*g,Unit*u){if(u&&(u->flagsEx&0x400))return GetServerUnit(g,u->ownerType,u->ownerId);return nullptr;}
inline DynamicPath* Path(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int NewSubtile(DynamicPath*p){if(!p)return 0;return p->flags&8;}
inline int X(Unit*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->fixed->x;default:if(u->path)return u->path->x;return 0;}}
inline int Y(Unit*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->fixed->y;default:if(u->path)return u->path->y;return 0;}}
inline int Skill(Unit*u){if(!u||u->type!=3)return 0;auto d=u->missile;if(!d)return 0;return d->skill;}
inline int Level(Unit*u){if(!u||u->type!=3)return 0;auto d=u->missile;if(!d)return 0;return d->level;}
// Full actual152B creation record from verified93847 and exact402010, natural alignment includes its tail padding.
struct MissileParams{unsigned flags;Unit*owner;Unit*origin;Unit*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level;char p44[0x24];int castId;char p6C[0x2C];};
static_assert(sizeof(MissileParams)==0x98,"actual creation record");
Unit* CreateMissile(Game*,MissileParams*); // 0x140407790
// Complete primary MissMode.cpp4707+supportedverified93847unpaired458D70, fixed srvdo table ordinal12.
// 0x1403F32F0
int MISSMODE_SrvDo12_DiabWallMaker(Game*g,Unit*u){auto record=MissileRecord(g,u);if(!record||record->sub[0]<0)return 2;if(!Owner(g,u))return 2;
 if(NewSubtile(Path(u))){const int x=X(u);const int y=Y(u);MissileParams params={};params.flags=0x21;params.owner=Owner(g,u);params.missile=record->sub[0];params.x=x;params.y=y;params.targetX=x;params.targetY=y;params.skill=Skill(u);params.level=Level(u);params.castId=u->castId;CreateMissile(g,&params);}
 return HandleCollision(g,u);}
