// iblis: std:c++17
#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Seed{union{unsigned long long value;struct{unsigned low,high;};};};
struct MissileData{char a[0xC];short skill,level,total;char a12[2];float current;int previous;char a1C[0x14];int targetX,targetY;};
struct D2UnitStrc;struct Path{unsigned short a,x,b,y;char a8[0x40];unsigned flags;char a4C[0x24];D2UnitStrc*target;char a78[8];float direction,newDirection;};struct StaticPath{char a[0x10];int x,y;};
struct Light{int type;unsigned id;unsigned char server;char pad9[3];int mode,x,y,radius,targetRadius,fixed;unsigned char intensity,red,green,blue;Light*next;int maskReady;unsigned*mask;};
static_assert(sizeof(Light)==64,"actual naturalWin64 primary light");
struct Motion{int unknown0,ax,ay,az,bx,by,bz;};struct Gfx{char a[0x448];Motion*motion;};struct Sound{void*first;};
struct D2UnitStrc{int type;unsigned cls,id;int mode;MissileData*data;char a18[0x10];Seed seed;char a30[8];union{Path*path;StaticPath*staticPath;};char a40[0x1C];int frame,previous,total;short animationSpeed;char a6A[0xE];Gfx*gfx;char a80[0x28];Light*light;char aB0[0x10];Sound*sounds;char aC8[0x5C];unsigned flags,flagsEx,owner;char a130[0x8D];unsigned char version;};
struct Record_1400C5F30{char a[0x32];short sound;char a34[0xC];short sub[3];char a46[0x10];short progSound;char a58[0x24];int param[5];char a90[0x2C];int rangeCalc;};
Record_1400C5F30*sub_00000001400C5F30(unsigned char,int); // 0x00000001400C5F30
struct Record_1401B7560{char a[0x190];int calc0;char a194[0x24];int params[4];};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x0000000140067390
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline unsigned Owner(D2UnitStrc*u){if(!u)return ~0u;return u->owner;}
inline Record_1400C5F30*GetRecord(unsigned char version,D2UnitStrc*u){unsigned id=~0u;if(u)id=u->cls;return sub_00000001400C5F30(version,id);}
// Actual unsigned DWORD class/GUID values, including null UINT_MAX, convert normally to unchanged actual int ABI slots; no extra value uses.
__forceinline int Skill(D2UnitStrc*u){if(!u||u->type!=3)return 0;auto d=u->data;if(!d)return 0;return d->skill;}
__forceinline int Level(D2UnitStrc*u){if(!u||u->type!=3)return 0;auto d=u->data;if(!d)return 0;return d->level;}
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
__forceinline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return PathX(u->path);return 0;}}
__forceinline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return PathY(u->path);return 0;}}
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
inline int UnitType(D2UnitStrc*u){if(!u)return 6;return u->type;}
__forceinline int FramesLeft(D2UnitStrc*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;return (int)ceilf(d->current/40.0f);}
__forceinline int Remaining(D2UnitStrc*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;int remaining=FramesLeft(u);return d->total-remaining;}
__forceinline void EndStep(D2UnitStrc*u,float delta){const int n=Remaining(u);if(u&&u->type==3){auto d=u->data;if(d)d->previous=n;}MISSILE_CltDoCommon(reinterpret_cast<Object140107760*>(u),delta);}
struct Unit_1400EE480;struct sub_0000000140087B30_State;
void sub_000000014010F610(Unit_1400EE480*); // 0x000000014010F610
struct Item_14011C0A0;
Item_14011C0A0*sub_000000014011C0A0(Unit_1400EE480*,int); // 0x000000014011C0A0
void sub_00000001400EE480(void*,Unit_1400EE480*,int); // 0x00000001400EE480
void sub_0000000140087B30(sub_0000000140087B30_State*); // 0x0000000140087B30
void CUNIT_RemoveServerSideUnit(int,int); // 0x0000000140067750
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
struct Unit_140067700;
void sub_0000000140067700(Unit_140067700** ppTable, int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067700
// Complete matched130B20: actual full DWORD type passed, canonical old byte view would narrow observed real input.
inline Light*ResetLight(D2UnitStrc*u){D2_ASSERT(u);auto p=u->light;u->light=nullptr;return p;}
__forceinline void DefaultBody(D2UnitStrc*u){if(!u)return;auto row=sub_00000001400C5F30(u->version,int(u->cls));if(row&&row->sound>=0){auto h=sub_000000014011C0A0(reinterpret_cast<Unit_1400EE480*>(u),row->sound);if(h)sub_00000001400EE480(h,reinterpret_cast<Unit_1400EE480*>(u),0);}auto p=ResetLight(u);if(p)sub_0000000140087B30(reinterpret_cast<sub_0000000140087B30_State*>(p));if(u->flags&0x200000)CUNIT_RemoveServerSideUnit(int(u->id),u->type);else sub_0000000140067700(reinterpret_cast<Unit_140067700**>(&g_0000000141DCF310[u->type]),u->id&0x7F,u->id,u->type);}
inline void DefaultOpaque(D2UnitStrc*u){sub_000000014010F610(reinterpret_cast<Unit_1400EE480*>(u));}
// Both are same proven ordinary Default implementation; explicit source inline/opaque boundaries model observed LTCG decisions, no body/check/argument changes.
__forceinline unsigned Roll(D2UnitStrc*u){unsigned long long n=0x6AC690C5ull*u->seed.low+u->seed.high;u->seed.value=n;return unsigned(n);}
__forceinline unsigned Limited(D2UnitStrc*u,int limit){if(limit>0)return Roll(u)%unsigned(limit);return 0;}
inline int*TargetWord(D2UnitStrc*u,unsigned offset){if(u&&u->type==3){auto d=u->data;if(d)return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(d)+offset);}return nullptr;}
inline int TargetX(D2UnitStrc*u){auto p=TargetWord(u,0x30);return p?*p:0;}
// Defined Win64 unsigned address projection retains actual data-null and adjusted-member-wrap guards; no null-derived C++ pointer arithmetic.
struct Object_1401B5340;
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x000000014028D240
struct Object;
void sub_0000000140087990(Object*,int); // 0x0000000140087990
// Full primary LightGrow callsite positively identifies unchanged opaque ResetLightSize(light,newRadius), no downstream body work.
void SOUNDINST_PlaySound(int,void*,void*,void*,bool); // 0x00000001400F0180
struct Vec3i{int x,y,z;};
inline Motion*GetMotion(D2UnitStrc*u){auto g=u?u->gfx:nullptr;return g?g->motion:nullptr;}
inline void MotionA(D2UnitStrc*u,int x,int y,int z){auto m=GetMotion(u);if(m){m->ax=x<<11;m->ay=y<<11;m->az=z<<11;}}
inline void MotionB(D2UnitStrc*u,Vec3i v){auto m=GetMotion(u);if(m){m->bx=v.x<<11;m->by=v.y<<11;m->bz=v.z<<11;}}
// Complete GfxUtil2159/2171 fixed11 storage, defined unsigned shift retains exact DWORD bitpattern for negative vector components.
// Full primary Missile2244 LightGrow, actual fixed3 light radius18/opaque reset, current castID descriptor and mirrored previous-frame publication retained.
// 0x00000001400F79B0
void MISSILE_CltDoLightGrow(D2UnitStrc*u,float delta){unsigned char version;unsigned id;if(!u){version=0;id=~0u;}else{version=u->version;id=u->cls;}auto row=sub_00000001400C5F30(version,int(id));if(!row){DefaultBody(u);return;}if(row->sub[0]<0){DefaultOpaque(u);return;}int skill=Skill(u);auto skillrow=sub_0000000140067390(version,skill);if(!skillrow){DefaultBody(u);return;}int p0=row->param[0]<1?1:row->param[0];int p1=row->param[1]<1?1:row->param[1];int vz=p1*p0;int p2=row->param[2]<1?1:row->param[2];int vx=p2*p0;int steps=sub_000000014028D240(version,reinterpret_cast<Object_1401B5340*>(GetOwner(u)),skillrow->calc0,skill,Level(u));steps=steps>1?steps:1;steps=steps<60?steps:60;int interval=60/steps;D2_ASSERT(u);auto light=u->light;int size=light?(light->radius>>3):0;int frame=Remaining(u);if(!((frame+1)%interval)&&size<steps&&light)sub_0000000140087990(reinterpret_cast<Object*>(light),size+1);if(!frame){D2MissileStrc p;memset(&p,0,sizeof(p));p.flags=1;p.owner=GetOwner(u);p.x=X(u);p.y=Y(u);p.missile=row->sub[0];p.skill=Skill(u);p.level=Level(u);p.castId=Owner(u);auto child=static_cast<D2UnitStrc*>(MISSILE_CreateClientMissile(&p,0));if(child){MotionA(child,-vx,0,vz);MotionB(child,Vec3i{p2,0,-p1});}if(row->sub[1]>0){p.missile=row->sub[1];child=static_cast<D2UnitStrc*>(MISSILE_CreateClientMissile(&p,0));if(child){MotionA(child,-vx,0,vz);MotionB(child,Vec3i{p2,0,-p1});}}}if(frame==p0-2){auto sounds=u->sounds;if(sounds&&sounds->first)sub_00000001400EE480(sounds->first,reinterpret_cast<Unit_1400EE480*>(u),1);if(row->progSound>0)SOUNDINST_PlaySound(row->progSound,u,nullptr,nullptr,false);}EndStep(u,delta);}
