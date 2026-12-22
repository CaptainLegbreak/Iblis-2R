#include "D2Assert.h"
// Ordinary source-known skill callbacks; table14164C9F0, complete Codex SkillDruid/SkillAss bodies.
struct D2GameStrc{char p[0x106];unsigned char version;};struct Unit;struct D2UnitStrc;
struct Path{unsigned short pad,x,pad4,y;char p8[0x70-8];Unit*target;};struct StaticPath{char p[0x10];int x,y;};
struct Stats{char p[0x1C];int flags;char p20[0xB30-0x20];unsigned states[1];};
struct Unit{int type,classId,id,mode;void*data;char p18[0x28-0x18];unsigned low,high;char p30[8];union{Path*path;StaticPath*staticPath;};char p40[0x4C-0x40];int anim,sequence,speed;char p58[4];int frame,previous,frameCount;char p68[0x88-0x68];Stats*stats;char p90[0xE8-0x90];int ownerType,ownerId;char pF0[0x124-0xF0];unsigned flags,flagsEx,context;char p130[0x1BD-0x130];unsigned char version;};
struct SkillRecord{char p[0x68];short missile;char p6A[0x80-0x6A];int auraLen;char p84[0xA0-0x84];short auraState,auraTarget;char pA4[0x190-0xA4];int calc0,calc1;};
struct Tables{char p[0x2D0];int stateCount;char p2D4[0xF98-0x2D4];unsigned long long monsterCount;char pFA0[0x1160-0xFA0];int missileCount;};
struct D2DataTablesSlotStrc{Tables*pDataTables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141E14C40
void* sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
inline Tables* Data(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].pDataTables;}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char p48[0x4];int range;char p60[0x68-0x60];int castId;char p6C[4];int initializer,initArg;char p78[0xA8-0x78];};
void* sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
int sub_00000001401B7730(Unit*u,int*outX,int*outY); // 0x1401B7730
int sub_0000000140200DF0(Unit*u,int id); // 0x140200DF0
// Non-original physical nullable-member view preserves the actual data30/data34 target fields and source guards.
inline int* TargetField(Unit*u,unsigned offset){if(!u||u->type!=3)return nullptr;auto data=u->data;if(!data)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(data)+offset);}
inline void SetX(Unit*u,int x){auto p=TargetField(u,0x30);if(p)*p=x;}
inline void SetY(Unit*u,int y){auto p=TargetField(u,0x34);if(p)*p=y;}
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
// Launches the skill's missile from the unit at its target, turned a quarter.
// 0x1401F8E20
int sub_00000001401F8E20(Unit*u,int skill,int level)
{
    unsigned char version=Version(u);
    if(!sub_000000014006CD90(version,skill))return 0;
    int id=sub_0000000140200DF0(u,skill);
    int x,y;
    if(id<0||id>=Data(version)->missileCount||!sub_00000001401B7730(u,&x,&y))return 0;
    if(u)u->flags|=0x40;
    D2MissileStrc p={};
    p.flags=2;
    p.missile=id;
    p.owner=reinterpret_cast<D2UnitStrc*>(u);
    p.origin=reinterpret_cast<D2UnitStrc*>(u);
    p.skill=skill;
    p.level=level;
    p.targetX=x-X(u);
    p.targetY=y-Y(u);
    auto missile=reinterpret_cast<Unit*>(sub_00000001401316E0(&p,0));
    if(!missile)return 0;
    SetX(missile,-p.targetY);
    SetY(missile,p.targetX);
    return 1;
}
