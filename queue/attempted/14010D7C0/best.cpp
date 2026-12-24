#include "D2Assert.h"
struct Seed_00000001400F5E10{unsigned nLowSeed,nHighSeed;};
struct Data{char gap[0xC];short skill,level,total;char gap12[2];float current;int elapsed;char gap1C[0x14];int targetX,targetY;};
struct sub_0000000140087B30_State;
struct Path;struct Gfx;
struct Object140107760{int type,classId,id,mode;Data*data;char gap18[0x10];Seed_00000001400F5E10 seed;char gap30[8];Path*path;char gap40[0x1C];int seqCurrent,seqPrevious;char gap64[0x14];Gfx*gfx;char gap80[0x28];sub_0000000140087B30_State*light;char gapB0[0x74];unsigned flags,flagsEx;int extra;char gap130[0x8D];unsigned char version;};
struct Record_1400C5F30{char gap[0x4E];short hitSub;char gap50[0x40];int hitParam0;};
Record_1400C5F30*sub_00000001400C5F30(unsigned char,int); // 0x1400C5F30
void sub_000000014010EBA0(Object140107760*,float); // 0x14010EBA0
struct Unit_000000014010F610;
void*sub_000000014011C0A0(Unit_000000014010F610*,int); // 0x14011C0A0
void sub_00000001400EE480(void*,Unit_000000014010F610*,int); // 0x1400EE480
void sub_0000000140087B30(sub_0000000140087B30_State*); // 0x140087B30
void sub_0000000140067750(int,int); // 0x140067750
void sub_0000000140067700(unsigned,int); // 0x140067700
// iblis: differs complete primary CUNIT_RemoveClientSideUnit takes DWORD UnitType; actual retail caller passes MOV EDX,dword unit.type, retaining all32 input bits instead of the registry low-byte view.
extern "C" float ceilf(float); // 0x141518C38
inline sub_0000000140087B30_State* ResetLight(Object140107760*u){D2_ASSERT(u);auto p=u->light;u->light=nullptr;return p;}
inline int UnitType(Object140107760*u){if(!u)return 6;return u->type;}
// Complete supported93847 1403BB0F0/1403BB1E0 frame helper layering; old file/line debug diagnostics are absent from these retail caller sites; actual current FOG asserts unchanged.
__forceinline int FramesLeft(Object140107760*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;return (int)ceilf(d->current/40.0f);}
__forceinline int Remaining(Object140107760*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;int remaining=FramesLeft(u);return d->total-remaining;}
inline void SetElapsed(Object140107760*u,int n){if(u&&u->type==3&&u->data)u->data->elapsed=n;}
struct Path{union{unsigned precisionX;struct{unsigned short fracX,x;};};union{unsigned precisionY;struct{unsigned short fracY,y;};};char gap8[8];int staticX,staticY;};
// Literal primary CLIENTS inline coordinates (Missile.cpp351): no unit assert; guarded PATH preconditions remain and optimize away.
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}
inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
inline int X(Object140107760*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return PathX(u->path);return 0;}}
inline int Y(Object140107760*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return PathY(u->path);return 0;}}
struct D2UnitStrc;struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==152,"actual descriptor");
void*sub_0000000140110210(D2MissileStrc*,int); // 0x140110210
struct Unit_140067500;struct Unit;
Unit*sub_0000000140067500(Unit_140067500*); // 0x140067500
inline D2UnitStrc*Owner(Object140107760*u){return reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(u)));}
inline int Level(Object140107760*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
// Complete established ordinary SEED API (Seed.h/Items621), full64 roll and unsigned limitedresult; high-before-low state publication.
inline unsigned long long Roll(Seed_00000001400F5E10*s){unsigned long long n=s->nHighSeed+0x6AC690C5ull*s->nLowSeed;s->nHighSeed=(unsigned)(n>>32);s->nLowSeed=(unsigned)n;return n;}
// Retail expands the complete known helper; first object retained two LOCALCALLs, confirmed by own Obj relocs.
__forceinline unsigned Limited(Seed_00000001400F5E10*s,int max){if(max<=0)return 0;if((max-1)&max)return (unsigned)Roll(s)%max;return(unsigned)(Roll(s)&(max-1));}
extern "C" void*memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
// Full primaryMissile5371; modern skill284 and castID publication are current local field/constant adaptations, all observed request fields retained. Signed-overflow-free wrapping native32 coordinate arithmetic is explicit.
// 0x14010D7C0
int sub_000000014010D7C0(Object140107760*u){unsigned char v;unsigned id;if(!u){v=0;id=~0u;}else{v=u->version;id=(unsigned)u->classId;}auto row=sub_00000001400C5F30(v,(int)id);if(!row||row->hitSub<0)return 1;auto owner=Owner(u);if(!owner)return 1;int seed=X(u);u->seed.nLowSeed=(unsigned)seed;u->seed.nHighSeed=666;int range=row->hitParam0<1?1:row->hitParam0;int x=X(u),y=Y(u);int bound=(int)(2u*(unsigned)range+1u);int tx=(int)((unsigned)x-(unsigned)range+Limited(&u->seed,bound));int ty=(int)((unsigned)y-(unsigned)range+Limited(&u->seed,bound));D2MissileStrc p;memset(&p,0,sizeof p);p.flags=0x20;p.owner=owner;p.origin=reinterpret_cast<D2UnitStrc*>(u);p.skill=284;p.level=Level(u);p.castId=u->extra;p.missile=row->hitSub;p.targetX=tx;p.targetY=ty;sub_0000000140110210(&p,0);return 1;}
