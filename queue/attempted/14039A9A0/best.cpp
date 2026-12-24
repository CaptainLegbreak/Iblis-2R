#include "D2Assert.h"
struct Unit;struct ActiveRoom;struct MonsterData;
struct MissileData{char p0[0xC];short skill,level;char p10[4];float frame;char p18[0x30-0x18];int targetX,targetY;};
struct DynamicPath{unsigned short offsetX,x,offsetY,y;char p8[8];unsigned short targetX,targetY;char p14[0x48-0x14];unsigned flags;char p4C[0x70-0x4C];Unit*target;};
struct StaticPath{char p0[0x10];int x,y;};
struct Unit{int type,classId,id,mode;union{MissileData*missile;MonsterData*monster;};char p18[0x38-0x18];union{DynamicPath*path;StaticPath*fixed;};char p40[0xE8-0x40];int ownerType,ownerId;char pF0[0x128-0xF0];unsigned flagsEx;int castId;char p130[0x158-0x130];Unit*next;};
struct Game{char p0[0x106];unsigned char version;};
struct MissilesTxt{char p0[0x3A];short sub[3];char p40[0x5C-0x40];int param[3];};
struct Record_1400C5F30;
Record_1400C5F30* GetMissileRecord(unsigned char,int); // 0x1400C5F30
Unit* GetServerUnit(Game*,int,int); // 0x14032BC80
// iblis: differs actual canonical Game/Unit source-supported prefix aliases.
int HandleCollision(Game*,Unit*); // 0x140399200
// Primary MissMode.cpp ordinary collision/update wrapper remains opaque.
inline int ClassId(Unit*u){if(!u)return -1;return u->classId;}
inline const MissilesTxt* MissileRecord(Game*g,Unit*u){return reinterpret_cast<const MissilesTxt*>(GetMissileRecord(g->version,ClassId(u)));}
inline Unit* Owner(Game*g,Unit*u){if(u&&(u->flagsEx&0x400))return GetServerUnit(g,u->ownerType,u->ownerId);return nullptr;}
inline DynamicPath* Path(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int NewSubtile(DynamicPath*p){if(!p)return 0;return p->flags&8;}
inline int X(Unit*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->fixed->x;default:if(u->path)return u->path->x;return 0;}}
inline int Y(Unit*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->fixed->y;default:if(u->path)return u->path->y;return 0;}}
inline int Skill(Unit*u){if(u&&u->type==3&&u->missile)return u->missile->skill;return 0;}
inline int Level(Unit*u){if(u&&u->type==3&&u->missile)return u->missile->level;return 0;}
extern "C" float ceilf(float); // 0x141518C38
// Identity independently established matched11C990/2D7780/401AE0 and actual matched2D76C0 frame getter.
void ValidateTarget(Game*,Unit*); // 0x14032D070
// iblis: differs actual primary SUnit.cpp754 calls ValidateTarget(game,unit); older one-formal declaration omits its live unit argument.
int EdgeDistance(Unit*,Unit*); // 0x1402818C0
int CalculatePath(DynamicPath*,Unit*,int,int); // 0x140224420
// Actual retail fourth mode1 retained alongside original path/unit/zero arguments.
inline Unit* Target(Game*g,Unit*u){ValidateTarget(g,u);auto path=Path(u);Unit*target=path?path->target:nullptr;if(target!=u)return target;return nullptr;}
// Actual whole matched2D76C0 source getter, runtime ceilf remains opaque.
inline int CurrentFrame(Unit*u){if(u&&u->type==3&&u->missile)return(int)ceilf(u->missile->frame/40.0f);return 0;}
inline void TargetPos(DynamicPath*p,int x,int y){if(p){p->targetX=static_cast<unsigned short>(x);p->targetY=static_cast<unsigned short>(y);p->target=nullptr;}}
// Full primary MissMode.cpp4642, fixed srvdo table ordinal11 and whole rare frame modulus/edge/target-step flow corroborated.
// 0x14039A9A0
int MISSMODE_SrvDo11_FingerMageSpider(Game*g,Unit*u){auto record=MissileRecord(g,u);if(!record)return 2;auto target=Target(g,u);auto owner=Owner(g,u);if(!target&&owner)target=Target(g,owner);
 if(target){int frames=record->param[0];if(frames<=0)frames=5;if(!(CurrentFrame(u)%frames)&&EdgeDistance(u,target)<=record->param[1]){const int x=X(u),y=Y(u),tx=X(target),ty=Y(target);int amount=record->param[2];if(amount<1)amount=1;int dx=0,dy=0;if(tx>x)dx=amount;else if(tx<x)dx=-amount;if(ty>y)dy=amount;else if(ty<y)dy=-amount;TargetPos(Path(u),dx+X(u),dy+Y(u));CalculatePath(Path(u),u,0,1);}}
 return HandleCollision(g,u);}
