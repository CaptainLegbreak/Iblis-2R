#include "D2Assert.h"
// Ordinary full SkillMonst source; real GetTargetUnit composition from SUnit.cpp754/Validate718.
struct D2GameStrc{char p[0x106];unsigned char version;};struct D2UnitStrc;struct D2ActiveRoomStrc;
struct Path{unsigned fx,fy;char p8[0x70-8];D2UnitStrc*target;};struct StaticPath{char p[0x10];int x,y;};
struct D2UnitStrc{int type;char p4[0x38-4];union{Path*path;StaticPath*staticPath;};char p40[0x6A-0x40];unsigned char action;char p6B[0x124-0x6B];unsigned flags,flagsEx,context;};
struct SkillRecord{char p[0x68];short missile;char p6A[0x190-0x6A];int calc0,calc1;};
void* sub_000000014006CD90(unsigned char,int); // 0x14006CD90
void Validate(D2GameStrc*,D2UnitStrc*); // 0x140378760
// iblis: differs complete source SUnit.cpp754 calls real ValidateTargetUnit with game/unit; weak one-formal declaration in matched46FF40 discarded physical unit slot.
inline D2UnitStrc* Target(D2GameStrc*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;auto target=p->target;return target!=u?target:nullptr;}
// Non-original inlining request for the actual source coordinate accessor observed inlined repeatedly in retail.
__forceinline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return (unsigned short)(u->path->fx>>16);return 0;}}
__forceinline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return (unsigned short)(u->path->fy>>16);return 0;}}
unsigned char sub_0000000140281230(D2UnitStrc*,int,int); // 0x140281230
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x14027EBF0
struct Object_1402019A0;struct Record_1400DD730;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x1400DD730
struct Tables{char p[0x1160];int count;};struct D2DataTablesSlotStrc{Tables*pDataTables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141E14C40
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char p48[0x68-0x48];int castId;char p6C[4];int initializer,initArg;char p78[0x98-0x78];};
D2UnitStrc* sub_0000000140407790(D2GameStrc*,D2MissileStrc*); // 0x140407790
int sub_000000014027DA70(D2UnitStrc*); // 0x14027DA70
int sub_000000014027DAD0(D2UnitStrc*); // 0x14027DAD0
struct PointU_14028BD30{unsigned x,y;};struct PointI_14028BD30{int x,y;};
void sub_000000014028BD30(PointU_14028BD30,PointU_14028BD30,PointI_14028BD30*,unsigned*); // 0x14028BD30
struct Mover_14026C0B0;
void sub_000000014026C0B0(Mover_14026C0B0*,float); // 0x14026C0B0
inline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].pDataTables->count;}
inline void Face(Path*path,int x,int y){PointU_14028BD30 from={path->fx,path->fy};PointU_14028BD30 to={(unsigned)((x<<16)+0x8000),(unsigned)((y<<16)+0x8000)};PointI_14028BD30 delta;unsigned direction;sub_000000014028BD30(from,to,&delta,&direction);sub_000000014026C0B0(reinterpret_cast<Mover_14026C0B0*>(path),(float)(unsigned char)direction);}
// Full SkillMonst.cpp1739 plus actual retail facing wrapper uses independently verified fixed-point angle and float-facing interfaces. No helper body/clobber reconstruction.
// 0x140479E70
int FingerMageSpider(D2GameStrc*g,D2UnitStrc*u,int skill,int level){auto r=reinterpret_cast<SkillRecord*>(sub_000000014006CD90(g->version,skill));if(!r)return 0;int id=r->missile;if(id<0||id>=Count(g->version))return 0;auto missile=sub_00000001400DD730(g->version,id);if(!missile)return 0;if(u)u->flags|=0x40;D2MissileStrc p={};p.missile=id;p.flags=3;p.owner=u;p.origin=u;p.x=X(u);p.y=Y(u);p.skill=skill;p.level=level;p.loops=sub_00000001402C1610(g->version,reinterpret_cast<Object_1402019A0*>(u),r->calc0,skill,level);auto target=Target(g,u);if(target){Face(u->path,X(target),Y(target));p.targetX=X(target)-X(u);p.targetY=Y(target)-Y(u);}else{p.targetX=sub_000000014027DA70(u)-X(u);p.targetY=sub_000000014027DAD0(u)-Y(u);}sub_0000000140407790(g,&p);return 1;}
