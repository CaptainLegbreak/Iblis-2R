#include "D2Assert.h"
struct Seed_0000000140116E40{unsigned nLowSeed,nHighSeed;};
struct Data{char gap[0xC];short skill,level,total;char gap12[2];float current;int elapsed;};
struct sub_0000000140098180_State;
struct Path;
struct Object140128690{int type,classId,id,mode;Data*data;char gap18[0x10];Seed_0000000140116E40 seed;char gap30[8];Path*path;char gap40[0x1C];int seqCurrent,seqPrevious;char gap64[0x44];sub_0000000140098180_State*light;char gapB0[0x74];unsigned flags;char gap128[0x95];unsigned char version;};
struct Record_1400DD730{char gap[0x32];short sound;char gap34[0xC];short sub0,sub1;char gap44[0x38];int p0,p1,p2,p3,p4;char gap90[0x119];unsigned char start,stop;};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x1400DD730
void sub_00000001401300B0(Object140128690*,float); // 0x1401300B0
void*sub_00000001401414C0(Object140128690*,int); // 0x1401414C0
void sub_000000014010D840(void*,Object140128690*,int); // 0x14010D840
void sub_0000000140098180(sub_0000000140098180_State*); // 0x140098180
void sub_000000014006EEE0(int,int); // 0x14006EEE0
void sub_000000014006EE70(int,int); // 0x14006EE70
extern "C" float ceilf(float); // 0x1415A72F8
inline sub_0000000140098180_State* ResetLight(Object140128690*u){D2_ASSERT(u);auto p=u->light;u->light=nullptr;return p;}
// Full primary Missile.cppCltDoDefault: ordinary opaque local unit sound/light/registry APIs; no downstream bodies reconstructed.
__forceinline void Default(Object140128690*u){if(!u)return;auto row=sub_00000001400DD730(u->version,u->classId);if(row&&row->sound>=0){auto sound=sub_00000001401414C0(u,row->sound);if(sound)sub_000000014010D840(sound,u,0);}auto light=ResetLight(u);if(light)sub_0000000140098180(light);if(u->flags&0x200000)sub_000000014006EEE0(u->id,u->type);else sub_000000014006EE70(u->id,u->type);}
inline int UnitType(Object140128690*u){if(!u)return 6;return u->type;}
// Complete supported93847 1403BB0F0/1403BB1E0 frame helper layering; old file/line debug diagnostics are absent from these retail caller sites; actual current FOG asserts unchanged.
__forceinline int FramesLeft(Object140128690*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;return (int)ceilf(d->current/40.0f);}
__forceinline int Remaining(Object140128690*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;int remaining=FramesLeft(u);return d->total-remaining;}
inline void SetElapsed(Object140128690*u,int n){if(u&&u->type==3&&u->data)u->data->elapsed=n;}
struct Path{unsigned short r0,x,r4,y;char gap8[8];union{int staticX;struct{unsigned short targetX,targetY;};};int staticY;char gap18[0x58];Object140128690*target;};
struct Unit_14006EC60;struct Unit;Unit*sub_000000014006EC60(Unit_14006EC60*); // 0x14006EC60
struct Unit_140076480;struct Room_140076480;Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x140076480
// Canonical opaque pointer ABI retained; complete source/current Homing consumer proves returned pointer is consumed as Unit(type/path fields), old matched Room label not changed here.
int sub_00000001402CADB0(Object140128690*,Object140128690*); // 0x1402CADB0
int sub_000000014026B2A0(Path*,Object140128690*,int,int); // 0x14026B2A0
// Source-known path calculation, actual modern fourth=1 retained.
inline Object140128690* Target(Object140128690*u){return reinterpret_cast<Object140128690*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)));}
__forceinline int X(Object140128690*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(Object140128690*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
inline void PathTarget(Object140128690*u,int x,int y){D2_ASSERT(u->type!=5);auto p=u->path;if(p){p->targetX=(unsigned short)x;p->targetY=(unsigned short)y;p->target=nullptr;}}
inline Path* Dynamic(Object140128690*u){D2_ASSERT(u->type!=5);return u->path;}
// Full primary Client/UNIT/Missile.cpp2865; actual modern delta/elapsed and four PathCalculate inputs retained. Local low32 coordinate addition explicitly represented without signed overflow.
// 0x14011A3A0
void sub_000000014011A3A0(Object140128690*u,float delta){unsigned char v;unsigned id;if(!u){v=0;id=~0u;}else{v=u->version;id=(unsigned)u->classId;}auto row=sub_00000001400DD730(v,(int)id);if(!row){Default(u);return;}auto owner=reinterpret_cast<Object140128690*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));if(!owner){Default(u);return;}auto target=Target(u);if(!target){target=Target(owner);if(!target){sub_00000001401300B0(u,delta);return;}}int rate=row->p2;if(rate<=0)rate=5;if(Remaining(u)%rate==0&&sub_00000001402CADB0(u,target)<=row->p3){int x=X(u),y=Y(u),tx=X(target),ty=Y(target);int step=row->p4;if(step<1)step=1;int ox=0,oy=0;if(tx>x)ox=step;else if(tx<x)ox=-step;if(ty>y)oy=step;else if(ty<y)oy=-step;int finalY=(int)((unsigned)Y(u)+(unsigned)oy);int finalX=(int)((unsigned)X(u)+(unsigned)ox);PathTarget(u,finalX,finalY);sub_000000014026B2A0(Dynamic(u),u,0,1);}SetElapsed(u,Remaining(u));sub_00000001401300B0(u,delta);}
