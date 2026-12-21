#include "D2Assert.h"
// Complete ordinary SkillMonst.cpp server-do source, independently anchored14164C9F0.
struct D2GameStrc{char p[0x106];unsigned char version;};struct D2UnitStrc;struct Object_1402019A0;
struct Path{unsigned short p,x,p4,y;};struct StaticPath{char p[0x10];int x,y;};
struct Unit{int type;char p4[0x38-4];union{Path*path;StaticPath*staticPath;};char p40[0x124-0x40];unsigned flags;};
struct SkillRecord{char p[0x68];short missile;char p6A[0x190-0x6A];int calc0,calc1;};
struct Tables{char p[0x1160];int missileCount;};struct D2DataTablesSlotStrc{Tables*pDataTables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141E14C40
void* sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char p48[0x68-0x48];int castId;char p6C[4];int initializer,initArg;char p78[0x98-0x78];};
D2UnitStrc* sub_0000000140407790(D2GameStrc*,D2MissileStrc*); // 0x140407790
int TargetXY(D2GameStrc*,Unit*,int*,int*); // 0x1403B4750
inline int MissileCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].pDataTables->missileCount;}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}
inline int Evaluate(D2GameStrc*g,Unit*u,int formula,int skill,int level){return sub_00000001402C1610(g->version,reinterpret_cast<Object_1402019A0*>(u),formula,skill,level);}
// Full SkillMonst.cpp2066 DesertTurret. Keep the original observed use of offsetX/6 for both origin components (the game also does so).
// Non-original loop boundary tests the real signed count before widening its proven-positive value to an unsigned64 remaining counter. Same iterations and state updates; the body never observes an induction index.
// 0x14047AD60
int DesertTurret(D2GameStrc*g,Unit*u,int skill,int level){auto record=reinterpret_cast<SkillRecord*>(sub_000000014006CD90(g->version,skill));if(!record)return 0;int id=record->missile;if(id<0||id>=MissileCount(g->version))return 0;if(u)u->flags|=0x40;int targetX,targetY;if(!TargetXY(g,u,&targetX,&targetY))return 0;const int x=X(u),y=Y(u);int dx=targetX-x,dy=targetY-y;if(!dx&&!dy)return 0;int bx=0,by=0;if(dx<0&&dy<0){bx=2;by=-2;}else if(dx==0&&dy<0){bx=2;}else if(dx>0&&dy<0){bx=2;by=2;}else if(dx>0&&dy==0){by=2;}else if(dx>0&&dy>0){bx=-2;by=2;}else if(dx==0&&dy>0){bx=-2;}else if(dx<0&&dy>0){bx=-2;by=-2;}else if(dx<0&&dy==0){by=-2;}int count=Evaluate(g,u,record->calc0,skill,level);dx-=count/2*bx;dy-=count/2*by;D2MissileStrc p={};p.flags=3;if(count>0){unsigned long long remaining=(unsigned)count;do{p.owner=reinterpret_cast<D2UnitStrc*>(u);p.x=x+dx/6;p.y=y+dx/6;p.targetX=dx;p.targetY=dy;p.level=level;p.missile=id;sub_0000000140407790(g,&p);dx+=bx;dy+=by;}while(--remaining);}return 1;}
