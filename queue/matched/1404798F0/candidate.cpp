#include "D2Assert.h"
// Complete ordinary SkillMonst.cpp server-do source, independently anchored14164C9F0.
struct D2GameStrc{char p[0x106];unsigned char version;};struct D2UnitStrc;struct Object_1402019A0;struct Record_1400DD730;
struct Path{unsigned short p,x,p4,y;};struct StaticPath{char p[0x10];int x,y;};
struct Unit{int type;char p4[0x38-4];union{Path*path;StaticPath*staticPath;};char p40[0x124-0x40];unsigned flags;};
struct SkillRecord{char p[0x68];short missile;char p6A[0x190-0x6A];int calc0,calc1;};struct MissileRecord{char p[0x5C];int param0,param1;};
struct Tables{char p[0x1160];int missileCount;};struct D2DataTablesSlotStrc{Tables*pDataTables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141E14C40
void* sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x1400DD730
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char p48[0x68-0x48];int castId;char p6C[4];int initializer,initArg;char p78[0x98-0x78];};
D2UnitStrc* sub_0000000140407790(D2GameStrc*,D2MissileStrc*); // 0x140407790
inline int MissileCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].pDataTables->missileCount;}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}
inline int Evaluate(D2GameStrc*g,Unit*u,int formula,int skill,int level){return sub_00000001402C1610(g->version,reinterpret_cast<Object_1402019A0*>(u),formula,skill,level);}
extern const int g_ringX[]; // 0x14171C7E0
extern const int g_ringY[]; // 0x14171C400
// Non-original ordinary const-reference max boundary for the actual at-least-one step clamp.
inline const int& Max(const int&a,const int&b){return a<b?b:a;}
// 0x1404798F0
int PrimePoisonNova(D2GameStrc*g,Unit*u,int skill,int level){auto record=reinterpret_cast<SkillRecord*>(sub_000000014006CD90(g->version,skill));if(!record)return 0;int id=record->missile;if(id<0||id>=MissileCount(g->version))return 0;auto mr=reinterpret_cast<MissileRecord*>(sub_00000001400DD730(g->version,id));if(!mr)return 0;if(u)u->flags|=0x40;D2MissileStrc p={};p.flags=31;p.owner=reinterpret_cast<D2UnitStrc*>(u);p.origin=reinterpret_cast<D2UnitStrc*>(u);p.missile=id;p.x=X(u);p.y=Y(u);p.level=level;p.loops=Evaluate(g,u,record->calc0,skill,level);p.velocity=mr->param0<<6;int step=Max(Evaluate(g,u,record->calc1,skill,level),1);for(int i=0;i<16;i+=2){p.targetX=g_ringX[i];p.targetY=g_ringY[i];sub_0000000140407790(g,&p);}p.velocity=mr->param1<<6;if(step>1){for(int i=0;i<15;i+=step){p.targetX=g_ringX[i+1];p.targetY=g_ringY[i+1];sub_0000000140407790(g,&p);}}return 1;}
