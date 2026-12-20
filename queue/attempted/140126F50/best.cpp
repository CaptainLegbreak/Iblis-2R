#include "D2Assert.h"
struct Seed_0000000140116E40{unsigned low,high;};
struct MissileData{char a[0xC];short skill,level;};
struct Gfx;
struct D2UnitStrc{int type,classId;char a8[8];MissileData*data;char a18[0x10];Seed_0000000140116E40 seed;char a30[8];void*path;char a40[0x38];Gfx*gfx;char a80[0xAC];int extra;char a130[0x8D];unsigned char version;};
struct Record_1400DD730{char a[0x4E];short first;char a50[0x40];int base,per,frames;};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x1400DD730
int sub_0000000140116E40(Seed_0000000140116E40*,int,int); // 0x140116E40
// Complete primary SubmitOwnerRequest role; modern extra plus two zero slots retained. Opaque ordinary client missile API, no body/clobber claim.
void sub_0000000140132810(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x140132810
inline unsigned char Version(D2UnitStrc*u){if(u)return u->version;return 0;}
inline int ClassId(D2UnitStrc*u){if(u)return u->classId;return -1;}
inline int Skill(D2UnitStrc*u){if(u&&u->type==3&&u->data)return u->data->skill;return 0;}
inline int Level(D2UnitStrc*u){if(u&&u->type==3&&u->data)return u->data->level;return 0;}
inline int Extra(D2UnitStrc*u){if(u)return u->extra;return -1;}
inline Record_1400DD730* Record(D2UnitStrc*u){if(!u)return sub_00000001400DD730(0,-1);return sub_00000001400DD730(u->version,u->classId);}
extern "C" void* memset(void*,int,unsigned long long);
struct Unit_14006EC60;
struct Unit;
Unit* sub_000000014006EC60(Unit_14006EC60*); // 0x14006EC60
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
void* sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
struct DynamicPath{unsigned short z,x,z4,y;};struct StaticPath{char a[16];int x,y;};
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return reinterpret_cast<StaticPath*>(u->path)->x;default:if(u->path)return reinterpret_cast<DynamicPath*>(u->path)->x;return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return reinterpret_cast<StaticPath*>(u->path)->y;default:if(u->path)return reinterpret_cast<DynamicPath*>(u->path)->y;return 0;}}
struct Record_1401B7560{char a[0x19C];int calc3;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
// Full ordinary CreateSpiralMissiles role, complete primary Skills.cpp1989, opaque unchanged two-formal API.
void sub_00000001401BBAE0(int,D2MissileStrc*); // 0x1401BBAE0
int sub_000000014027DA70(D2UnitStrc*); // 0x14027DA70
int sub_000000014027DAD0(D2UnitStrc*); // 0x14027DAD0
struct Vec3{int x,y,z;};struct Motion{unsigned flags;Vec3 position,velocity;int unused1C,unused20,accel;char a28[0x18];int param0,param1;float time;};struct Gfx{char a[0x448];Motion*motion;};
inline Gfx*GetGfx(D2UnitStrc*u){if(u)return u->gfx;return nullptr;}
inline Motion*GetMotion(D2UnitStrc*u){auto gfx=GetGfx(u);if(gfx)return gfx->motion;return nullptr;}
inline void MotionParams(D2UnitStrc*u,int a,int b){auto motion=GetMotion(u);if(motion){motion->flags|=4;motion->param0=a;motion->param1=b;}}
// Full primary GfxUtil494 ballistic source, modern float-time field; explicit unsigned intermediate gives defined observed Win64 low32 product, then exact signed half/negation/division. The half can never be INT_MIN, frames clamped positive.
// Labelled const-reference max models the actual positive frame clamp; equality selects1 exactly as native.
inline const int& MaxFrames(const int&a,const int&b){return a>b?a:b;}
inline void Ballistic(D2UnitStrc*u,int inputFrames){auto m=GetMotion(u);if(!m)return;m->flags|=2;int acceleration=m->accel;const int frames=MaxFrames(inputFrames,1);m->position.x=0;m->position.y=0;m->position.z=0;m->time=static_cast<float>(static_cast<int>(static_cast<unsigned>(frames)*40u));if(!acceleration){acceleration=-0x1000;m->accel=acceleration;}m->velocity.x=0;m->velocity.y=0;const int product=static_cast<int>(static_cast<unsigned>(frames)*static_cast<unsigned>(frames)*static_cast<unsigned>(acceleration));m->velocity.z=-(product/2)/frames;}
inline void ClearFlag(D2UnitStrc*u){auto m=GetMotion(u);if(m)m->flags&=~2u;}
// Full primary Client/UNIT/Missile.cpp5333 Lob, all actual local modern descriptor/motion fields. All called ordinary APIs matched/known opaque, no downstream code work.
// 0x140126F50
int sub_0000000140126F50(D2UnitStrc*u,D2UnitStrc*hit){unsigned char version;unsigned classId;if(!u){version=0;classId=~0u;}else{version=u->version;classId=static_cast<unsigned>(u->classId);}auto row=sub_00000001400DD730(version,static_cast<int>(classId));if(!row||row->first<0)return 1;D2MissileStrc p;memset(&p,0,sizeof p);p.flags=0x21;p.owner=reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));p.x=X(u);p.y=Y(u);p.skill=Skill(u);p.level=Level(u);p.castId=Extra(u);p.missile=row->first;p.targetX=sub_000000014027DA70(u);p.targetY=sub_000000014027DAD0(u);auto sub=reinterpret_cast<D2UnitStrc*>(sub_00000001401316E0(&p,0));if(!sub)return 1;MotionParams(sub,row->base,row->per);Ballistic(sub,row->frames);ClearFlag(sub);return 1;}



