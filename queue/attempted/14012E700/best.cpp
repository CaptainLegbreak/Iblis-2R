#include "D2Assert.h"
struct Seed_0000000140116E40{unsigned nLowSeed,nHighSeed;};
struct Data{char gap[0xC];short skill,level,total;char gap12[2];float current;int elapsed;char gap1C[0x14];int targetX,targetY;};
struct sub_0000000140098180_State;
struct Path;struct Gfx;
struct Object140128690{int type,classId,id,mode;Data*data;char gap18[0x10];Seed_0000000140116E40 seed;char gap30[8];Path*path;char gap40[0x1C];int seqCurrent,seqPrevious;char gap64[0x14];Gfx*gfx;char gap80[0x28];sub_0000000140098180_State*light;char gapB0[0x74];unsigned flags,flagsEx;int extra;char gap130[0x8D];unsigned char version;};
struct Record_1400DD730{char gap[0x4E];short hitSub;char gap50[0x40];int hitParam0;};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x1400DD730
void sub_00000001401300B0(Object140128690*,float); // 0x1401300B0
struct Unit_0000000140130B20;
void*sub_00000001401414C0(Unit_0000000140130B20*,int); // 0x1401414C0
void sub_000000014010D840(void*,Unit_0000000140130B20*,int); // 0x14010D840
void sub_0000000140098180(sub_0000000140098180_State*); // 0x140098180
void sub_000000014006EEE0(int,int); // 0x14006EEE0
void sub_000000014006EE70(unsigned,int); // 0x14006EE70
// iblis: differs complete primary CUNIT_RemoveClientSideUnit takes DWORD UnitType; actual retail caller passes MOV EDX,dword unit.type, retaining all32 input bits instead of the registry low-byte view.
extern "C" float ceilf(float); // 0x1415A72F8
inline sub_0000000140098180_State* ResetLight(Object140128690*u){D2_ASSERT(u);auto p=u->light;u->light=nullptr;return p;}
inline int UnitType(Object140128690*u){if(!u)return 6;return u->type;}
// Complete supported93847 1403BB0F0/1403BB1E0 frame helper layering; old file/line debug diagnostics are absent from these retail caller sites; actual current FOG asserts unchanged.
__forceinline int FramesLeft(Object140128690*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;return (int)ceilf(d->current/40.0f);}
__forceinline int Remaining(Object140128690*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;int remaining=FramesLeft(u);return d->total-remaining;}
inline void SetElapsed(Object140128690*u,int n){if(u&&u->type==3&&u->data)u->data->elapsed=n;}
struct Path{union{unsigned precisionX;struct{unsigned short fracX,x;};};union{unsigned precisionY;struct{unsigned short fracY,y;};};char gap8[8];int staticX,staticY;};
// Literal primary CLIENTS inline coordinates (Missile.cpp351): no unit assert; guarded PATH preconditions remain and optimize away.
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}
inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
inline int X(Object140128690*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return PathX(u->path);return 0;}}
inline int Y(Object140128690*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return PathY(u->path);return 0;}}
struct D2UnitStrc;struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==152,"actual descriptor");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
struct Unit_14006EC60;struct Unit;
Unit*sub_000000014006EC60(Unit_14006EC60*); // 0x14006EC60
inline D2UnitStrc*Owner(Object140128690*u){return reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));}
inline int Level(Object140128690*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
// Complete established ordinary SEED API (Seed.h/Items621), full64 roll and unsigned limitedresult; high-before-low state publication.
inline unsigned long long Roll(Seed_0000000140116E40*s){unsigned long long n=s->nHighSeed+0x6AC690C5ull*s->nLowSeed;s->nHighSeed=(unsigned)(n>>32);s->nLowSeed=(unsigned)n;return n;}
// Retail expands the complete known helper; first object retained two LOCALCALLs, confirmed by own Obj relocs.
__forceinline unsigned Limited(Seed_0000000140116E40*s,int max){if(max<=0)return 0;if((max-1)&max)return (unsigned)Roll(s)%max;return(unsigned)(Roll(s)&(max-1));}
extern "C" void*memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
// Full primaryMissile5371; modern skill284 and castID publication are current local field/constant adaptations, all observed request fields retained. Signed-overflow-free wrapping native32 coordinate arithmetic is explicit.
// 0x14012E700
int sub_000000014012E700(Object140128690*u){unsigned char v;unsigned id;if(!u){v=0;id=~0u;}else{v=u->version;id=(unsigned)u->classId;}auto row=sub_00000001400DD730(v,(int)id);if(!row||row->hitSub<0)return 1;auto owner=Owner(u);if(!owner)return 1;int seed=X(u);u->seed.nLowSeed=(unsigned)seed;u->seed.nHighSeed=666;int range=row->hitParam0<1?1:row->hitParam0;int x=X(u),y=Y(u);int bound=(int)(2u*(unsigned)range+1u);int tx=(int)((unsigned)x-(unsigned)range+Limited(&u->seed,bound));int ty=(int)((unsigned)y-(unsigned)range+Limited(&u->seed,bound));D2MissileStrc p;memset(&p,0,sizeof p);p.flags=0x20;p.owner=owner;p.origin=reinterpret_cast<D2UnitStrc*>(u);p.skill=284;p.level=Level(u);p.castId=u->extra;p.missile=row->hitSub;p.targetX=tx;p.targetY=ty;sub_00000001401316E0(&p,0);return 1;}
