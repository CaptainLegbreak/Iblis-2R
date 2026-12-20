#include "D2Assert.h"
struct Seed_0000000140116E40{unsigned nLowSeed,nHighSeed;};
struct Data{char gap[0xC];short skill,level,total;char gap12[2];float current;int elapsed;};
struct sub_0000000140098180_State;struct Gfx;
struct Object140128690{int type,classId,id,mode;Data*data;char gap18[0x10];Seed_0000000140116E40 seed;char gap30[0x2C];int seqCurrent,seqPrevious;char gap64[0x14];Gfx*gfx;char gap80[0x28];sub_0000000140098180_State*light;char gapB0[0x74];unsigned flags;char gap128[0x95];unsigned char version;};
struct Record_1400DD730{char gap[0x32];short sound;char gap34[0xC];short sub0,sub1;char gap44[0x38];int p0,p1,p2;char gap88[0x121];unsigned char start,stop;};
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
// Full primary Missile.cppCltDoDefault: ordinary opaque local unit sound/light/registry APIs; no downstream bodies reconstructed.
__forceinline void Default(Object140128690*u){if(!u)return;auto row=sub_00000001400DD730(u->version,u->classId);if(row&&row->sound>=0){auto sound=sub_00000001401414C0(reinterpret_cast<Unit_0000000140130B20*>(u),row->sound);if(sound)sub_000000014010D840(sound,reinterpret_cast<Unit_0000000140130B20*>(u),0);}auto light=ResetLight(u);if(light)sub_0000000140098180(light);if(u->flags&0x200000)sub_000000014006EEE0(u->id,u->type);else sub_000000014006EE70(u->id,u->type);}
struct Motion{unsigned flags;int ax,ay,az,bx,by,bz;};struct Gfx{char gap[0x448];Motion*motion;};
// Full primary CUNIT_GetGfxData / Gfx2570 / GfxUtil2159/2171 hierarchy. Native wrap32 fixed-point stores explicit, no added checks or read.
inline Gfx*GfxData(Object140128690*u){if(u)return u->gfx;return nullptr;}
inline Motion*GetMotion(Object140128690*u){auto g=GfxData(u);if(g)return g->motion;return nullptr;}
inline void MotionA(Object140128690*u,int x,int y,int z){auto m=GetMotion(u);if(m){m->ax=(int)((unsigned)x<<11);m->ay=(int)((unsigned)y<<11);m->az=(int)((unsigned)z<<11);}}
inline void MotionB(Object140128690*u,int x,int y,int z,int shift){auto m=GetMotion(u);if(m){if(shift){m->bx=(int)((unsigned)x<<11);m->by=(int)((unsigned)y<<11);m->bz=(int)((unsigned)z<<11);}else{m->bx=x;m->by=y;m->bz=z;}}}
// Complete ordinary CommonMissile accessor boundary; current setters preserve all null/type checks.
inline int UnitType(Object140128690*u){if(!u)return 6;return u->type;}
inline Data*MissileData(Object140128690*u){if(!u)return nullptr;if(UnitType(u)==3)return u->data;return nullptr;}
inline void Total(Object140128690*u,int n){auto d=MissileData(u);if(d){int c=n>-32768?n:-32768;c=c<32767?c:32767;d->total=(short)c;}}
inline void Current(Object140128690*u,int n){auto d=MissileData(u);if(d)d->current=(float)(int)(40u*(unsigned)n);}
// Complete sourceMissile2000, actualmodern floatcurrent at14. No assumptions about row lookup or receiver null; actual Default opaque APIs unchanged.
// 0x140119330
void sub_0000000140119330(Object140128690*u){unsigned char v;unsigned id;if(!u){v=0;id=~0u;}else{v=u->version;id=(unsigned)u->classId;}auto row=sub_00000001400DD730(v,(int)id);if(!row){Default(u);return;}int speed=row->p1>1?row->p1:1;int range=speed>row->p0?speed:row->p0;MotionA(u,0,0,range);MotionB(u,0,0,(int)(0u-(unsigned)speed),1);int frames=range/speed;Total(u,frames);Current(u,frames);}
