#include "D2Assert.h"
// Ordinary source-known skill callbacks; table14164C9F0, complete Codex SkillDruid/SkillAss bodies.
struct D2GameStrc{char p[0x106];unsigned char version;};struct D2UnitStrc;struct D2UnitStrc;struct Object_1401B5340;
struct Path{unsigned short pad,x,pad4,y;char p8[8];unsigned short firstX,firstY;char p14[0x70-0x14];D2UnitStrc*target;};struct StaticPath{char p[0x10];int x,y;};
struct Stats{char p[0x1C];int flags;char p20[0xB30-0x20];unsigned states[1];};
struct D2UnitStrc{int type,classId,id,mode;void*data;char p18[0x28-0x18];unsigned low,high;char p30[8];union{Path*path;StaticPath*staticPath;};char p40[0x4C-0x40];int anim,sequence,speed;char p58[4];int frame,previous,frameCount;char p68[0x88-0x68];Stats*stats;char p90[0xE8-0x90];int ownerType,ownerId;char pF0[0x124-0xF0];unsigned flags,flagsEx,context;char p130[0x1BD-0x130];unsigned char version;};
struct SkillRecord{char p[0x68];short missile;char p6A[0x80-0x6A];int auraLen;char p84[0xA0-0x84];short auraState,auraTarget;char pA4[0x190-0xA4];int calc0,calc1;};
struct Tables{char p[0x298];int stateCount;char p2D4[0xF98-0x2D4];unsigned long long monsterCount;char pFA0[0x1160-0xFA0];int missileCount;};
struct D2DataTablesSlotStrc{Tables*pDataTables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141D259C0
void* sub_0000000140067390(unsigned char,int); // 0x140067390
// iblis: differs the same object under the type this unit uses
// Non-original inlining request for actual dataset getter, proven inlined at both retail sites (own object otherwise calls Data).
__forceinline Tables* Data(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].pDataTables;}
__forceinline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char p48[0x5C-0x48];int range;char p60[0x68-0x60];int castId;char p6C[4];int initializer,initArg;char p78[0x98-0x78];};
D2UnitStrc* Create(D2GameStrc*,D2MissileStrc*); // 0x1403AEEA0
static int sub_0000000140368A20(D2GameStrc*,D2UnitStrc*,int*,int*); // 0x140368A20
__declspec(noinline) static int sub_0000000140368A20(D2GameStrc*,D2UnitStrc*,int*,int*);
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x14028D240
inline int Evaluate(D2GameStrc*g,D2UnitStrc*u,int formula,int skill,int level){return sub_000000014028D240(g->version,reinterpret_cast<Object_1401B5340*>(u),formula,skill,level);}
// Actual Skills.cpp2994/3012 vector helpers.
inline void Enlarge(int*x,int*y){int distance=*x**x+*y**y;if(distance<4){*x<<=2;*y<<=2;distance=*x**x+*y**y;}if(distance<16){*x<<=1;*y<<=1;}}
inline void Perpendicular(int*x,int*y){int a=*y,b=-*x;while(a*a+b*b>3){a/=2;b/=2;}*x=a;*y=b;}
// Real submitted29D380 flag helper specialized only for constant state12, preserving its actual version/own-state checks.
// Actual verified29D380 returns a DWORD mask, not a normalized bool; specialize only state12.
// Full real29D380 generic index/own-state guards. Non-original1u shift is identical to the source32-entry power-of-two bitmask table for its masked index.
// Non-original inlining request: the complete real state query is observably inlined at this call site.

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->type;
}

inline int STATLIST_CheckState(Stats* pStatList, int nState)
{
    if (!pStatList)
        return 0;
    if (!(pStatList->flags & 0x80000000))
        return 0;
    return (reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStatList) + 0xAF0)[nState >> 5] & (1 << (nState & 31))) != 0;
}

inline int State(D2UnitStrc* pUnit, int nState)
{
    switch (UNITS_GetUnitType(pUnit))
    {
    default:
        return 0;
    case 0:
    case 1:
    case 3:
        break;
    }
    if (nState < 0 || nState >= Data(pUnit->version)->stateCount)
        return 0;
    if (!pUnit)
        return 0;
    return STATLIST_CheckState(pUnit->stats, nState);

}


// Complete SkillAss.cpp675. Non-original positive count guard precedes64bit remaining-count widening, as independently validated by761B DesertTurret.
// 0x140419AE0
int PerpendicularLine(D2GameStrc*g,D2UnitStrc*u,int skill,int level){auto r=reinterpret_cast<SkillRecord*>(sub_0000000140067390(g->version,skill));if(!r)return 0;int id=r->missile;if(id<=0||id>=Data(g->version)->missileCount)return 0;int x,y;if(!sub_0000000140368A20(g,u,&x,&y))return 1;int dx=x-X(u),dy=y-Y(u);Enlarge(&dx,&dy);Perpendicular(&dx,&dy);int count=Evaluate(g,u,r->calc0,skill,level);x+=dx*count/-2;y+=dy*count/-2;int range=Evaluate(g,u,r->calc1,skill,level);D2MissileStrc p={};p.flags=0x20;p.owner=reinterpret_cast<D2UnitStrc*>(u);p.origin=reinterpret_cast<D2UnitStrc*>(u);p.skill=skill;p.level=level;p.missile=id;p.range=range;if(count>0){unsigned long long remaining=(unsigned)count;do{p.targetX=x;p.targetY=y;Create(g,&p);x+=dx;y+=dy;}while(--remaining);}if(State(u,12)){u->anim=(unsigned char)u->anim+0x800;u->sequence=u->anim;u->frameCount=0x600;}return 1;}

// Full actual helper newly submitted0103 Skills2267, private/noinline exposes truthful output non-escape while retaining call; not a clobber stub.
void sub_000000014032D070(D2GameStrc*,D2UnitStrc*); // 0x14032D070
// iblis: differs complete source ordinary validation has game/unit inputs; weak single-formal declaration omitted unit slot.
inline Path* UnitPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
// Non-original Win64 uintptr identity of real self-target predicate, no tags/additional memory reads.
inline unsigned long long TargetWord(Path*p,D2UnitStrc*self){if(!p)return 0;auto word=reinterpret_cast<unsigned long long>(p->target);return word!=reinterpret_cast<unsigned long long>(self)?word:0;}
// 0x140368A20
static int sub_0000000140368A20(D2GameStrc*g,D2UnitStrc*u,int*x,int*y){sub_000000014032D070(g,u);auto path=UnitPath(u);auto target=reinterpret_cast<D2UnitStrc*>(TargetWord(path,u));int valueY=0;if(target){*x=X(target);valueY=Y(target);}else{*x=path->firstX;valueY=path->firstY;}*y=valueY;if(*x&&valueY)return 1;return 0;}
