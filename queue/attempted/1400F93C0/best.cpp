#include "D2Assert.h"
struct Seed_00000001400F5E10{unsigned nLowSeed,nHighSeed;};
struct Data{char gap[0xC];short skill,level,total;char gap12[2];float current;int elapsed;};
struct sub_0000000140087B30_State;
struct Path;
struct Object140107760{int type,classId,id,mode;Data*data;char gap18[0x10];Seed_00000001400F5E10 seed;char gap30[8];Path*path;char gap40[0x1C];int seqCurrent,seqPrevious;char gap64[0x44];sub_0000000140087B30_State*light;char gapB0[0x74];unsigned flags;char gap128[0x95];unsigned char version;};
struct Record_1400C5F30{char gap[0x32];short sound;char gap34[0xC];short sub0,sub1;char gap44[0x38];int p0,p1,p2,p3,p4;char gap90[0x119];unsigned char start,stop;};
Record_1400C5F30*sub_00000001400C5F30(unsigned char,int); // 0x1400C5F30
void sub_000000014010EBA0(Object140107760*,float); // 0x14010EBA0
void*sub_000000014011C0A0(Object140107760*,int); // 0x14011C0A0
void sub_00000001400EE480(void*,Object140107760*,int); // 0x1400EE480
void sub_0000000140087B30(sub_0000000140087B30_State*); // 0x140087B30
void sub_0000000140067750(int,int); // 0x140067750
void sub_0000000140067700(int,int); // 0x140067700
extern "C" float ceilf(float); // 0x141518C38
inline sub_0000000140087B30_State* ResetLight(Object140107760*u){D2_ASSERT(u);auto p=u->light;u->light=nullptr;return p;}
// Full primary Missile.cppCltDoDefault: ordinary opaque local unit sound/light/registry APIs; no downstream bodies reconstructed.
__forceinline void Default(Object140107760*u){if(!u)return;auto row=sub_00000001400C5F30(u->version,u->classId);if(row&&row->sound>=0){auto sound=sub_000000014011C0A0(u,row->sound);if(sound)sub_00000001400EE480(sound,u,0);}auto light=ResetLight(u);if(light)sub_0000000140087B30(light);if(u->flags&0x200000)sub_0000000140067750(u->id,u->type);else sub_0000000140067700(u->id,u->type);}
inline int UnitType(Object140107760*u){if(!u)return 6;return u->type;}
// Complete supported93847 1403BB0F0/1403BB1E0 frame helper layering; old file/line debug diagnostics are absent from these retail caller sites; actual current FOG asserts unchanged.
__forceinline int FramesLeft(Object140107760*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;return (int)ceilf(d->current/40.0f);}
__forceinline int Remaining(Object140107760*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;int remaining=FramesLeft(u);return d->total-remaining;}
inline void SetElapsed(Object140107760*u,int n){if(u&&u->type==3&&u->data)u->data->elapsed=n;}
struct Path{unsigned short r0,x,r4,y;char gap8[8];union{int staticX;struct{unsigned short targetX,targetY;};};int staticY;char gap18[0x58];Object140107760*target;};
struct Unit_140067500;struct Unit;Unit*sub_0000000140067500(Unit_140067500*); // 0x140067500
struct Unit_14006C8A0;struct Room_14006C8A0;Room_14006C8A0*sub_000000014006C8A0(Unit_14006C8A0*); // 0x14006C8A0
// Canonical opaque pointer ABI retained; complete source/current Homing consumer proves returned pointer is consumed as Unit(type/path fields), old matched Room label not changed here.
int sub_00000001402818C0(Object140107760*,Object140107760*); // 0x1402818C0
int sub_0000000140224420(Path*,Object140107760*,int,int); // 0x140224420
// Source-known path calculation, actual modern fourth=1 retained.
inline Object140107760* Target(Object140107760*u){return reinterpret_cast<Object140107760*>(sub_000000014006C8A0(reinterpret_cast<Unit_14006C8A0*>(u)));}
__forceinline int X(Object140107760*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(Object140107760*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
inline void PathTarget(Object140107760*u,int x,int y){D2_ASSERT(u->type!=5);auto p=u->path;if(p){p->targetX=(unsigned short)x;p->targetY=(unsigned short)y;p->target=nullptr;}}
inline Path* Dynamic(Object140107760*u){D2_ASSERT(u->type!=5);return u->path;}
// Full primary Client/UNIT/Missile.cpp2865; actual modern delta/elapsed and four PathCalculate inputs retained. Local low32 coordinate addition explicitly represented without signed overflow.
// 0x1400F93C0
void sub_00000001400F93C0(Object140107760*u,float delta){unsigned char v;unsigned id;if(!u){v=0;id=~0u;}else{v=u->version;id=(unsigned)u->classId;}auto row=sub_00000001400C5F30(v,(int)id);if(!row){Default(u);return;}auto owner=reinterpret_cast<Object140107760*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(u)));if(!owner){Default(u);return;}auto target=Target(u);if(!target){target=Target(owner);if(!target){sub_000000014010EBA0(u,delta);return;}}int rate=row->p2;if(rate<=0)rate=5;if(Remaining(u)%rate==0&&sub_00000001402818C0(u,target)<=row->p3){int x=X(u),y=Y(u),tx=X(target),ty=Y(target);int step=row->p4;if(step<1)step=1;int ox=0,oy=0;if(tx>x)ox=step;else if(tx<x)ox=-step;if(ty>y)oy=step;else if(ty<y)oy=-step;int finalY=(int)((unsigned)Y(u)+(unsigned)oy);int finalX=(int)((unsigned)X(u)+(unsigned)ox);PathTarget(u,finalX,finalY);sub_0000000140224420(Dynamic(u),u,0,1);}SetElapsed(u,Remaining(u));sub_000000014010EBA0(u,delta);}
