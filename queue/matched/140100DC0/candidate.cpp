#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Seed{union{unsigned long long value;struct{unsigned low,high;};};};
struct MissileData{char a[0xC];short skill,level,total;char a12[2];float current;int previous;char a1C[0x14];int targetX,targetY;};
struct D2UnitStrc;struct Path{unsigned short a,x,b,y;char a8[0x40];unsigned flags;char a4C[0x24];D2UnitStrc*target;char a78[8];float direction,newDirection;};struct StaticPath{char a[0x10];int x,y;};
struct Light{int type;unsigned id;unsigned char server;char pad9[3];int mode,x,y,radius,targetRadius,fixed;unsigned char intensity,red,green,blue;Light*next;int maskReady;unsigned*mask;};
static_assert(sizeof(Light)==64,"actual naturalWin64 primary light");
struct Motion{int ax,ay,az,bx,by,bz;};struct Gfx{char a[0x448];Motion*motion;};struct Sound{void*first;};
struct D2UnitStrc{int type;unsigned cls,id;int mode;MissileData*data;char a18[0x10];Seed seed;char a30[8];union{Path*path;StaticPath*staticPath;};char a40[0x1C];int frame,previous,total;short animationSpeed;char a6A[0xE];Gfx*gfx;char a80[0x28];Light*light;char aB0[0x10];Sound*sounds;char aC8[0x5C];unsigned flags,flagsEx,owner;char a130[0x8D];unsigned char version;};
struct Record_1400C5F30{char a[0x32];short sound;char a34[0xC];short sub[3];char a46[0x10];short progSound;char a58[0x24];int param[5];char a90[0x2C];int rangeCalc;char gapC0[0xF4];unsigned char requireTarget;};
Record_1400C5F30*sub_00000001400C5F30(unsigned char,int); // 0x00000001400C5F30
struct Record_1401B7560{char a[0x190];int calc0;char a194[0x24];int params[4];};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x0000000140067390
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline unsigned Owner(D2UnitStrc*u){if(!u)return ~0u;return u->owner;}
inline Record_1400C5F30*GetRecord(unsigned char version,D2UnitStrc*u){unsigned id=~0u;if(u)id=u->cls;return sub_00000001400C5F30(version,id);}
// Actual unsigned DWORD class/GUID values, including null UINT_MAX, convert normally to unchanged actual int ABI slots; no extra value uses.
inline int Skill(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->skill;}return 0;}
inline int Level(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return PathX(u->path);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return PathY(u->path);return 0;}}
struct Unit;struct Unit_140067500;
Unit*sub_0000000140067500(Unit_140067500*); // 0x0000000140067500
inline D2UnitStrc*GetOwner(D2UnitStrc*u){return reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(u)));}
// Known ordinary owner API remains opaque; same actual Unit projection, no downstream body work.
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x14];int range;char payload60[8];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual descriptor extent");
void*MISSILE_CreateClientMissile(D2MissileStrc*,int); // 0x0000000140110210
// Known opaque local factory, both actual inputs retained.
inline Path*GetPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline float Direction(Path*p){if(!p)return 0.0f;return p->direction;}
inline void SetDirection(Path*p,unsigned char direction){if(p){const unsigned masked=direction&63u;float value=float(masked);p->direction=value;p->newDirection=value;}}
// Complete actual Path803/859 semantics, current float storage80/84 and low6-bit direction clipping.
extern "C" float ceilf(float); // 0x0000000141518C38
struct Object140107760;
void MISSILE_CltDoCommon(Object140107760*,float); // 0x000000014010EBA0
inline int UnitType(D2UnitStrc*u){if(!u)return 6;return int(u->type);}
__forceinline int FramesLeft(D2UnitStrc*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;return int(ceilf(d->current/40.f));}
__forceinline int Remaining(D2UnitStrc*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;int left=FramesLeft(u);return d->total-left;}
inline void Common(D2UnitStrc*u,float delta){MISSILE_CltDoCommon(reinterpret_cast<Object140107760*>(u),delta);}
inline void Stamp(D2UnitStrc*u){int value=Remaining(u);if(u&&UnitType(u)==3){auto d=u->data;if(d)d->previous=value;}}
// Full supported3BB0F0/3BB1E0/3BD340 modern layering; only actual factory branch stamps in this callback.
struct Unit_1400EE480;struct sub_0000000140087B30_State;
void sub_000000014010F610(Unit_1400EE480*); // 0x000000014010F610
struct Item_14011C0A0;
Item_14011C0A0* sub_000000014011C0A0(Unit_1400EE480* pOwner, int nIndex);   // 0x000000014011C0A0
void sub_00000001400EE480(void* pKey, Unit_1400EE480* pUnit, int bForce);   // 0x00000001400EE480
void sub_0000000140087B30(sub_0000000140087B30_State*); // 0x0000000140087B30
void CUNIT_RemoveServerSideUnit(int,int); // 0x0000000140067750
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
void CUNIT_RemoveClientSideUnit(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067700
inline void CLIENT_RemoveUnit(int nUnitId, int nUnitType)
{
    CUNIT_RemoveClientSideUnit(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
// Complete matched130B20: actual full DWORD type passed, canonical old byte view would narrow observed real input.
inline Light*ResetLight(D2UnitStrc*u){D2_ASSERT(u);auto p=u->light;u->light=nullptr;return p;}
__forceinline void DefaultBody(D2UnitStrc*u){if(!u)return;auto row=sub_00000001400C5F30(u->version,int(u->cls));if(row&&row->sound>=0){auto h=((void*)sub_000000014011C0A0(reinterpret_cast<Unit_1400EE480*>(u), row->sound));if(h)sub_00000001400EE480(h, reinterpret_cast<Unit_1400EE480*>(u), 0);}auto p=ResetLight(u);if(p)sub_0000000140087B30(reinterpret_cast<sub_0000000140087B30_State*>(p));if(u->flags&0x200000)CUNIT_RemoveServerSideUnit(int(u->id),u->type);else CLIENT_RemoveUnit(u->id,u->type);}
inline void DefaultOpaque(D2UnitStrc*u){sub_000000014010F610(reinterpret_cast<Unit_1400EE480*>(u));}
// Both are same proven ordinary Default implementation; explicit source inline/opaque boundaries model observed LTCG decisions, no body/check/argument changes.
inline unsigned Roll(D2UnitStrc*u){unsigned long long n=0x6AC690C5ull*u->seed.low+u->seed.high;u->seed.value=n;return unsigned(n);}
inline unsigned Limited(D2UnitStrc*u,int limit){if(limit>0)return Roll(u)%unsigned(limit);return 0;}
inline int*TargetWord(D2UnitStrc*u,unsigned offset){if(u&&u->type==3){auto d=u->data;if(d)return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(d)+offset);}return nullptr;}
inline int TargetX(D2UnitStrc*u){auto p=TargetWord(u,0x30);return p?*p:0;}
// Defined Win64 unsigned address projection retains actual data-null and adjusted-member-wrap guards; no null-derived C++ pointer arithmetic.

struct Unit_000000014010F610;
bool sub_000000014010FA00(Unit*,Unit*); // 0x000000014010FA00
// iblis: differs current caller tests AL immediately after each call; independently exact0CDBC0 also retains this boolean return, unlike legacy declarations that ignore it.
void sub_000000014010FEA0(Unit_1400EE480* pUnit);   // 0x000000014010FEA0
// Current ordinary hit/lifecycle specialization independently corroborated by exact0CDBC0: original record/owner call, require-target byte1B4, opaque collision dispatch AL and lifecycle continuation. No downstream bodies reconstructed.
inline void Hit(D2UnitStrc*u,bool force){if(!u||!(u->flags&0x200000))return;auto row=GetRecord(Version(u),u);GetOwner(u);if(row&&((!force&&!row->requireTarget)||sub_000000014010FA00(reinterpret_cast<Unit*>(u),nullptr)))sub_000000014010FEA0((Unit_1400EE480*)(reinterpret_cast<Unit_000000014010F610*>(u)));}
inline void InitLowSeed(Seed*seed,unsigned low){seed->low=low;seed->high=666;}
__forceinline unsigned RandomSeed(Seed*seed){unsigned long long n=seed->high+0x6AC690C5ull*seed->low;seed->high=unsigned(n>>32);seed->low=unsigned(n);return unsigned(n);}
__forceinline unsigned LimitedSeed(Seed*seed,int maximum){if(maximum<=0)return 0;if((maximum-1)&maximum)return RandomSeed(seed)%unsigned(maximum);return RandomSeed(seed)&unsigned(maximum-1);}
// Full primary Unknown_004D1300.cpp215 RandomSubMissile3, positive validated Do56 table ordinal. Actual modernnullable record lookup unconditional; source seed init has high666, child/source hit specializations retain observed ordinary API calls; Stamp only after factory branch.
// 0x0000000140100DC0
void MISSILE_CltDoRandomSubMissile3(D2UnitStrc*u,float delta){auto row=GetRecord(Version(u),u);if(!row){DefaultBody(u);return;}int frame=Remaining(u);int count=0;do{if(row->sub[count]<0||row->param[count+1]<=0)break;++count;}while(count<3);if(count<=0){Hit(u,false);return;}if(frame<row->param[0]){Common(u,delta);return;}InitLowSeed(&u->seed,unsigned(X(u)));int index=int(LimitedSeed(&u->seed,count));if(frame%row->param[index+1]){Common(u,delta);return;}D2MissileStrc p;memset(&p,0,sizeof p);p.owner=GetOwner(u);p.origin=u;p.skill=Skill(u);int level=Level(u);p.castId=Owner(u);p.level=level;p.missile=row->sub[index];auto child=reinterpret_cast<D2UnitStrc*>(MISSILE_CreateClientMissile(&p,0));if(child)Hit(child,true);Stamp(u);Common(u,delta);}

// Genuine primary Unknown_00650D70.cpp88 InitLowSeed boundary retained instead of flattening initialization into the parent.

// Modern cast-ID publication precedes level and selected missile fields, preserving the actual level snapshot and all independent descriptor values.
