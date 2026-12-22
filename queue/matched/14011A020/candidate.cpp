#include "D2Assert.h"
struct Seed_0000000140116E40{unsigned nLowSeed,nHighSeed;};
struct Data{char gap[0xC];short skill,level,total;char gap12[2];float current;int elapsed;};
struct sub_0000000140098180_State;
struct Object140128690{int type,classId,id,mode;Data*data;char gap18[0x10];Seed_0000000140116E40 seed;char gap30[0x2C];int seqCurrent,seqPrevious;char gap64[0x44];sub_0000000140098180_State*light;char gapB0[0x74];unsigned flags;char gap128[0x95];unsigned char version;};
struct Record_1400DD730{char gap[0x32];short sound;char gap34[0xC];short sub0,sub1;char gap44[0x38];int p0,p1,p2;char gap88[0x121];unsigned char start,stop;};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x1400DD730
void sub_00000001401300B0(Object140128690*,float); // 0x1401300B0
struct Unit_14010D840;
struct Item_1401414C0;
Item_1401414C0* sub_00000001401414C0(Unit_14010D840* pOwner, int nIndex);   // 0x00000001401414C0
void sub_000000014010D840(void* pKey, Unit_14010D840* pUnit, int bForce);   // 0x000000014010D840
void sub_0000000140098180(sub_0000000140098180_State*); // 0x140098180
void sub_000000014006EEE0(int,int); // 0x14006EEE0
void sub_000000014006EE70(unsigned,int); // 0x14006EE70
// iblis: differs complete primary CUNIT_RemoveClientSideUnit takes DWORD UnitType; actual retail caller passes MOV EDX,dword unit.type, retaining all32 input bits instead of registry low-byte view.
extern "C" float ceilf(float); // 0x1415A72F8
inline sub_0000000140098180_State* ResetLight(Object140128690*u){D2_ASSERT(u);auto p=u->light;u->light=nullptr;return p;}
// Full primary Missile.cppCltDoDefault: ordinary opaque local unit sound/light/registry APIs; no downstream bodies reconstructed.
__forceinline void Default(Object140128690*u){if(!u)return;auto row=sub_00000001400DD730(u->version,u->classId);if(row&&row->sound>=0){auto sound=((void*)sub_00000001401414C0(reinterpret_cast<Unit_14010D840*>(u), row->sound));if(sound)sub_000000014010D840(sound, reinterpret_cast<Unit_14010D840*>(u), 0);}auto light=ResetLight(u);if(light)sub_0000000140098180(light);if(u->flags&0x200000)sub_000000014006EEE0(u->id,u->type);else sub_000000014006EE70(u->id,u->type);}
inline int UnitType(Object140128690*u){if(!u)return 6;return u->type;}
// Complete supported93847 1403BB0F0/1403BB1E0 frame helper layering; old file/line debug diagnostics are absent from these retail caller sites; actual current FOG asserts unchanged.
__forceinline int FramesLeft(Object140128690*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;return (int)ceilf(d->current/40.0f);}
__forceinline int Remaining(Object140128690*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;int remaining=FramesLeft(u);return d->total-remaining;}
inline void SetElapsed(Object140128690*u,int n){if(u&&u->type==3&&u->data)u->data->elapsed=n;}
struct Record_1401B7560{char gap[0x190];int calc0,calc1;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
struct Unit_14006EC60;
struct Unit;
Unit*sub_000000014006EC60(Unit_14006EC60*); // 0x14006EC60
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
int sub_0000000140116E40(Seed_0000000140116E40*,int,int); // 0x140116E40
Object140128690*sub_0000000140119010(Object140128690*,int,int,int); // 0x140119010
void sub_0000000140119330(Object140128690*); // 0x140119330
inline int Skill(Object140128690*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->skill;}return 0;}
inline int Level(Object140128690*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
// Complete primary Client/UNIT/Missile.cpp4204, all modern dataset/formula/floatdelta slots retained. No networking implementation; source-known local spawn/update APIs opaque.
// 0x14011A020
void sub_000000014011A020(Object140128690*u,float delta){unsigned char v;unsigned id;if(!u){v=0;id=~0u;}else{v=u->version;id=(unsigned)u->classId;}struct {int value;int level;Object_1402019A0*owner;int range;} local;auto row=sub_00000001400DD730(v,(int)id);if(!row||row->sub0<0){Default(u);return;}local.range=row->sub0;if(row->sub1>local.range){D2_ASSERT(u);local.range=sub_0000000140116E40(&u->seed,local.range,row->sub1);}int skill=Skill(u);auto skillRow=sub_000000014006CD90(v,skill);if(!skillRow){Default(u);return;}local.owner=reinterpret_cast<Object_1402019A0*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));local.level=Level(u);local.value=sub_00000001402C1610(v,local.owner,skillRow->calc0,skill,local.level);int b=sub_00000001402C1610(v,local.owner,skillRow->calc1,skill,local.level);if(b&&local.value>0){auto made=sub_0000000140119010(u,local.value,b,local.range);if(made)sub_0000000140119330(made);SetElapsed(u,Remaining(u));sub_00000001401300B0(u,delta);return;}Default(u);}
