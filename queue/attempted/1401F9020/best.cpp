#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
#define MAXV(a,b) ((a)>(b)?(a):(b))
#define MINV(a,b) ((a)<(b)?(a):(b))
struct Seed{unsigned low,high;};struct DynamicPath{unsigned short z,x,z4,y;char a8[8];unsigned short tx,ty;char a14[0x5C];void*target;char a78[0x44];unsigned char distance,maxDistance;};struct StaticPath{char a[0x10];int x,y;};
struct MissileData{char a[0x10];short totalFrames;float currentTime;};struct Vec3{int x,y,z;};struct Motion{unsigned flags;Vec3 a,b;};struct Gfx{char a[0x448];Motion*motion;};
struct D2UnitStrc{int type,id;char a8[0x20];Seed seed;char a30[8];union{DynamicPath*path;StaticPath*staticPath;};char a40[0x28];short animSpeed;char a6A[0xE];Gfx*gfx;char a80[0x13D];unsigned char version;};
// Actual data pointer10 shares the real Unit tagged union with unit-specific payload; use a separate prefix view, exactly as public D2Structs union.
struct MissileUnitView{int type,id;char a8[8];MissileData*data;};
struct Record_1401B7560{char a[0x140];short missileA,missileB;char b[0x28];int calc[2];};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
struct Record_1400DD730;
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x1400DD730
struct MissileRow{char a[0x60];int param1;char b[0x5C];unsigned char velocity;char c[0xDF];unsigned char animLength;};
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
struct Unit_140076480;struct Room_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x140076480
struct Unit_140075E70;
void sub_0000000140075E70(Unit_140075E70*,int); // 0x140075E70
struct Unit;
int sub_00000001401B7730(Unit*,int*,int*); // 0x1401B7730
void sub_0000000140280E80(D2UnitStrc*,int,int); // 0x140280E80
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"verified actual descriptor");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
struct Tables{char a[0x1160];int count;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141E14C40
// iblis: differs established16B slots and actual missile-count projection.
extern const int gaLobVelocityBonus[5]; // 0x14171F938
char*Events(); // 0x14028B4C0
void Notify(char*,D2UnitStrc*const*); // 0x1400780C0
// iblis: differs established generic notificationAPI; actualpayload single Unit pointer as verified1C3130.
struct MotionTimingInput{char prefix[0x18];float value;};
extern MotionTimingInput*g_0000000141E11688; // 0x141E11688
void sub_00000001400C9CD0(D2UnitStrc*,float); // 0x1400C9CD0
// Whole primary GfxUtil385 UpdateMotion role, actual modern secondfloat copied unchanged from global+18; no unproved semantic name/body reconstruction.
__forceinline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
__forceinline int Type(D2UnitStrc*u){if(!u)return 6;return u->type;}
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
__forceinline DynamicPath*GetPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
__forceinline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}
__forceinline void Target(DynamicPath*p,unsigned short x,unsigned short y){if(p){p->tx=x;p->ty=y;p->target=nullptr;}}
__forceinline void Distance(DynamicPath*p,unsigned char d){if(p){if(d>=0x4D)d=0x4D;p->maxDistance=d;p->distance=d;}}
__forceinline Motion*GetMotion(D2UnitStrc*u){if(!u)return nullptr;auto g=u->gfx;if(!g)return nullptr;return g->motion;}
__forceinline int Height(D2UnitStrc*u){auto m=GetMotion(u);if(m)return m->a.z>>11;return 0;}
// Non-original explicit Win64 modulo32 fixedpoint conversion avoids undefined negative signed-leftshift while preserving every native low32 bit.
__forceinline int Fixed(int x){return static_cast<int>(static_cast<unsigned>(x)<<11);}
__forceinline void A(D2UnitStrc*u,int z){auto m=GetMotion(u);if(m){m->a.x=0;m->a.y=0;m->a.z=Fixed(z);}}
__forceinline void B(D2UnitStrc*u,int z){auto m=GetMotion(u);if(m){m->b.x=0;m->b.y=0;m->b.z=Fixed(z);}}
__forceinline void Speed(D2UnitStrc*u,int speed){u->animSpeed=MINV(MAXV(speed,0),0x7FFF);auto signal=Events()+0x168;D2UnitStrc*event=u;Notify(signal,&event);}
__forceinline void Total(D2UnitStrc*u,int frames){auto v=reinterpret_cast<MissileUnitView*>(u);if(u&&Type(u)==3&&v->data){frames=MINV(MAXV(frames,-32768),32767);v->data->totalFrames=static_cast<short>(frames);}}
__forceinline void Current(D2UnitStrc*u,int frames){auto v=reinterpret_cast<MissileUnitView*>(u);if(u&&Type(u)==3&&v->data){const int time=static_cast<int>(static_cast<unsigned>(frames)*40u);v->data->currentTime=static_cast<float>(time);}}
__forceinline unsigned Random(Seed*s){const unsigned long long value=static_cast<unsigned long long>(s->low)*0x6AC690C5u+s->high;s->high=static_cast<unsigned>(value>>32);s->low=static_cast<unsigned>(value);return static_cast<unsigned>(value);}
// Full primary SkillDesc5438 LobMissile, all current local modern frame/motion fields and opaqueAPI inputs retained; no downstream/protected/network implementation.
// 0x1401F9020
int sub_00000001401F9020(D2UnitStrc*u,int id,int level){const auto version=Version(u);auto row=sub_000000014006CD90(version,id);if(!row)return 0;const int missile=row->missileA;if(missile<0||missile>=GetTables(version)->count)return 0;auto info=reinterpret_cast<MissileRow*>(sub_00000001400DD730(version,missile));if(!info)return 0;int alt=row->missileB;if(alt<0||alt>=GetTables(version)->count)alt=-1;auto target=reinterpret_cast<D2UnitStrc*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)));if(target){Target(GetPath(u),static_cast<unsigned short>(X(target)),static_cast<unsigned short>(Y(target)));sub_0000000140075E70(reinterpret_cast<Unit_140075E70*>(u),1);}int tx,ty;if(!sub_00000001401B7730(reinterpret_cast<Unit*>(u),&tx,&ty))return 0;if(!target)sub_0000000140280E80(u,tx,ty);D2MissileStrc p;memset(&p,0,sizeof(p));p.flags=0x25;p.owner=u;p.x=X(u);p.y=Y(u);p.skill=id;p.level=level;p.targetX=tx;p.targetY=ty;const int height=static_cast<int>(static_cast<unsigned>(sub_00000001402C1610(version,reinterpret_cast<Object_1402019A0*>(u),row->calc[0],id,level))+static_cast<unsigned>(Height(u)));const int frames=static_cast<int>(static_cast<unsigned>(sub_00000001402C1610(version,reinterpret_cast<Object_1402019A0*>(u),row->calc[1],id,level))+static_cast<unsigned>(info->param1));int speed=info->animLength<<8;int fall=static_cast<int>(0u-2u*static_cast<unsigned>(height));if(frames){speed/=frames;fall/=frames;}p.missile=missile;if(alt>0&&(Random(&u->seed)&1))p.missile=alt;p.velocity=info->velocity+gaLobVelocityBonus[Random(&u->seed)%5];auto result=reinterpret_cast<D2UnitStrc*>(sub_00000001401316E0(&p,0));if(result){Distance(GetPath(result),static_cast<unsigned char>(frames));Speed(result,speed);Total(result,frames);Current(result,frames);A(result,height);sub_00000001400C9CD0(result,g_0000000141E11688->value);B(result,fall);}return 1;}
