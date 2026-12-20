#include "D2Assert.h"
struct Seed_0000000140116E40{unsigned nLowSeed,nHighSeed;};
struct Data{char gap[0xC];short skill,level,total;char gap12[2];float current;int elapsed;char gap1C[0x14];int targetX,targetY;};
struct sub_0000000140098180_State;
struct Path;struct Gfx;
struct Object140128690{int type,classId,id,mode;Data*data;char gap18[0x10];Seed_0000000140116E40 seed;char gap30[8];Path*path;char gap40[0x1C];int seqCurrent,seqPrevious;char gap64[0x14];Gfx*gfx;char gap80[0x28];sub_0000000140098180_State*light;char gapB0[0x74];unsigned flags,flagsEx;int extra;char gap130[0x8D];unsigned char version;};
extern "C" float ceilf(float); // 0x1415A72F8
inline int UnitType(Object140128690*u){if(!u)return 6;return u->type;}
// Complete supported93847 1403BB0F0/1403BB1E0 frame helper layering; old file/line debug diagnostics are absent from these retail caller sites; actual current FOG asserts unchanged.
__forceinline int FramesLeft(Object140128690*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;return (int)ceilf(d->current/40.0f);}
__forceinline int Remaining(Object140128690*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;int remaining=FramesLeft(u);return d->total-remaining;}
inline void SetElapsed(Object140128690*u,int n){if(u&&u->type==3&&u->data)u->data->elapsed=n;}
struct Path{union{unsigned precisionX;struct{unsigned short fracX,x;};};union{unsigned precisionY;struct{unsigned short fracY,y;};};char gap8[8];union{int staticX;struct{unsigned short targetX,targetY;};};int staticY;char gap18[0x30];unsigned flags;char gap4C[0x24];Object140128690*target;char gap78[8];float direction,newDirection;};
struct Motion{int unused,x,y,z;};struct Gfx{char gap[0x448];Motion*motion;};
struct D2UnitStrc;struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg;int input9=0;char payload7C[0x10];bool unknown8C=false;int unknown90=0;};
static_assert(sizeof(D2MissileStrc)==152,"actual descriptor");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
inline int Skill(Object140128690*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->skill;}return 0;}
inline int Level(Object140128690*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
inline int Extra(Object140128690*u){if(!u)return -1;return u->extra;}

// Complete primary ordinary SeedLimited API; native expands complete body, all actual parentstate reads/writes retained.
inline unsigned long long Roll(Seed_0000000140116E40*s){unsigned long long n=s->nHighSeed+0x6AC690C5ull*s->nLowSeed;s->nLowSeed=(unsigned)n;s->nHighSeed=(unsigned)(n>>32);return n;}
__forceinline unsigned Limited(Seed_0000000140116E40*s,int max){if(max<=0)return 0;if((max-1)&max)return (unsigned)Roll(s)%max;return(unsigned)(Roll(s)&(max-1));}
inline Seed_0000000140116E40*GetSeed(Object140128690*u){D2_ASSERT(u);return &u->seed;}
// non-original: labelled physical address view retains observed LEA+nullable-result TEST at the real target field; no extra reads or altered valid-object addresses.
inline int*TargetXValue(Object140128690*u){if(!u||u->type!=3||!u->data)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(u->data)+0x30);}
inline int*TargetYValue(Object140128690*u){if(!u||u->type!=3||!u->data)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(u->data)+0x34);}
inline void SetTargetX(Object140128690*u,int n){auto p=TargetXValue(u);if(p)*p=n;}
inline void SetTargetY(Object140128690*u,int n){auto p=TargetYValue(u);if(p)*p=n;}
__forceinline void Stamp(Object140128690*u){int elapsed=Remaining(u);if(u&&UnitType(u)==3){auto d=u->data;if(d)d->elapsed=elapsed;}}
// Full primaryMissile4476 old4CE530. Positively identified modernorder(owner,parent,id,spread) from wholeparent26; castID and parentelapsedstamp are actual current local additions. Factory staysopaque2args; returneddescriptor coords reread AFTERfactory, no purity assumption.
// 0x14011D560
Object140128690*sub_000000014011D560(D2UnitStrc*owner,Object140128690*parent,int missile,int spread){D2MissileStrc p={};p.flags=2;p.missile=missile;p.owner=owner;p.origin=reinterpret_cast<D2UnitStrc*>(parent);p.skill=Skill(parent);p.level=Level(parent);p.castId=Extra(parent);int bound=(int)(2u*(unsigned)spread+1u);p.targetX=(int)(Limited(GetSeed(parent),bound)-(unsigned)spread);int y=(int)(Limited(GetSeed(parent),bound)-(unsigned)spread);p.targetY=y;if(!p.targetX&&!y)p.targetX=(int)(Limited(GetSeed(parent),(int)((unsigned)spread-1u))+1u);auto child=reinterpret_cast<Object140128690*>(sub_00000001401316E0(&p,0));if(child){SetTargetX(child,p.targetX);SetTargetY(child,p.targetY);}Stamp(parent);return child;}
