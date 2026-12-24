#include "D2Assert.h"
struct D2UnitStrc;struct Object_1402019A0;
struct Path{unsigned short r0,x,r4,y;char gap8[8];int staticX,staticY;char gap18[0x68];float direction,newDirection;};
struct MissileData{unsigned short r0,r2,streamId,streamRange;short unknown8,activate;char gapC[4];short total,unknown12;float current;char gap18[0x18];int targetX,targetY;};
struct Seed{unsigned low,high;};struct Gfx;
struct Unit{int type,cls,id,mode;MissileData*data;char gap18[0x10];Seed seed;char gap30[8];Path*path;char gap40[0x28];unsigned short animSpeed;char gap6A[0xE];Gfx*gfx;char gap80[0xA4];unsigned flags;unsigned flagsEx;int castId;char gap130[0x8D];unsigned char version;};
struct Record_1401B7560{char prefix[0x84];int rangeCalc;char gap88[0xB8];short missileA,missileB,missileC;char gap146[0x26];int clientCalc[3];char gap178[0x18];int calc0,calc1;char gap198[0x20];int params[8];};
__declspec(noalias) Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs same actual Skills record fields range84/missile140/142/calc190/194.
__declspec(noalias) int sub_00000001401B7730(Unit*,int*,int*); // 0x1401B7730
// iblis: differs actual Unit prefix identity, complete source-known target position API opaque.
__declspec(noalias) int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;unsigned unused48,unused4C;int frame,activate,attack,range,light;char gap64[4];int castId;char gap6C[4];int initializer,initArg;char payload78[0x20];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual standard spawn descriptor");
__declspec(noalias) void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
// Known modern local CreateClientMissile API, observed second zero input preserved.
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline int Evaluate(unsigned char v,Unit*u,int calc,int id,int level){return sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(u),calc,id,level);}
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}
inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
__forceinline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return PathX(u->path);return 0;}}
__forceinline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return PathY(u->path);return 0;}}
struct Tables{char gap[0x1160];int missiles;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141E14C40
// iblis: differs actual16B slots/missileCount1160.
__forceinline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->missiles;}
struct Unit_140076480;struct Room_140076480;
__declspec(noalias) Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x140076480
__declspec(noalias) int sub_0000000140200DF0(Unit*,int); // 0x140200DF0
inline int Type(Unit*u){if(!u)return 6;return u->type;}
inline unsigned Guid(Unit*u){if(!u)return ~0u;return static_cast<unsigned>(u->id);}
inline int*TargetXValue(Unit*u){if(Type(u)!=3||!u->data)return nullptr;return &u->data->targetX;}
inline int*TargetYValue(Unit*u){if(Type(u)!=3||!u->data)return nullptr;return &u->data->targetY;}
inline void TargetX(Unit*u,int v){auto p=TargetXValue(u);if(p)*p=v;}
inline void TargetY(Unit*u,int v){auto p=TargetYValue(u);if(p)*p=v;}
struct Vec3{int x,y,z;};struct Motion{unsigned flags;Vec3 a,b;char gap1C[0xC];Vec3 c;};struct Gfx{char gap[0x448];Motion*motion;};
inline Gfx*Graphics(Unit*u){if(!u)return nullptr;return u->gfx;}
inline Motion*GetMotion(Unit*u){auto g=Graphics(u);if(g)return g->motion;return nullptr;}
inline int Total(Unit*u){if(u->type==3&&u->data)return u->data->total;return 0;}
inline int ClampShort(int frame){int n=frame>-32768?frame:-32768;return n<32767?n:32767;}
inline void SetTotal(Unit*u,int frame){if(u->type==3&&u->data)u->data->total=static_cast<short>(ClampShort(frame));}
inline void Current(Unit*u,int frame){if(u->type==3&&u->data)u->data->current=static_cast<float>(static_cast<int>(static_cast<unsigned>(frame)*40u));}
inline void Activate(Unit*u,int frame){if(u->type==3&&u->data)u->data->activate=static_cast<short>(ClampShort(frame));}
__declspec(noalias) Unit*sub_000000014006EC60(Unit*); // 0x14006EC60
__declspec(noalias) void sub_00000001400C9CD0(Unit*,float); // 0x1400C9CD0
// Source-known ordinary GFXUTIL_UpdateMotion role from complete LaunchMotion4778; actual modern timestep float retained, body opaque.
struct TickState{char gap[0x18];float delta;};extern TickState*g_tick; // 0x141E11688
inline int TypeValue(Unit*u){if(!u)return 6;return u->type;}
inline int Extra(Unit*u){if(!u)return -1;return u->castId;}
__forceinline Unit*Request(Unit*u,int missile,int id,int level){if(!u)return nullptr;int cast=Extra(u);Unit*owner=u;if(TypeValue(u)!=0&&TypeValue(u)!=1){owner=sub_000000014006EC60(u);if(!owner)return nullptr;}int x,y;if(!sub_00000001401B7730(owner,&x,&y))return nullptr;D2MissileStrc p={};p.targetX=x;p.targetY=y;p.flags=0x420;p.owner=reinterpret_cast<D2UnitStrc*>(owner);p.level=level;p.origin=reinterpret_cast<D2UnitStrc*>(u);p.skill=id;p.castId=cast;p.missile=missile;return reinterpret_cast<Unit*>(sub_00000001401316E0(&p,0));}
inline int AZ(Unit*u){auto m=GetMotion(u);if(m)return m->a.z>>11;return 0;}
inline void A(Unit*u,int z){auto m=GetMotion(u);if(m){m->a.x=0;m->a.y=0;m->a.z=static_cast<int>(static_cast<unsigned>(z)<<11);}}
inline void B(Unit*u,int z){auto m=GetMotion(u);if(m){m->b.x=0;m->b.y=0;m->b.z=static_cast<int>(static_cast<unsigned>(z)<<11);}}
// Full primary SkillDesc.cpp5522 +4778 LaunchMotion and Missile5536 complete pure local Request; all actual modern fields/timestep retained.
// 0x1401F9580
int sub_00000001401F9580(Unit*u,int id,int level){auto v=Version(u);auto row=sub_000000014006CD90(v,id);if(!row)return 0;int missile=sub_0000000140200DF0(u,id);if(missile<0||missile>=Count(v))return 0;int x,y;if(!sub_00000001401B7730(u,&x,&y))return 0;if(u)u->flags|=0x40;auto made=Request(u,missile,id,level);if(!made)return 0;int frames=Total(made);int az=AZ(u);int height=static_cast<int>(static_cast<unsigned>(Evaluate(v,u,row->clientCalc[1],id,level))+static_cast<unsigned>(az));int fall=frames?-(height/frames):-(height/2);A(made,height);B(made,fall);sub_00000001400C9CD0(made,g_tick->delta);return 1;}
