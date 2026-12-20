#include "D2Assert.h"
struct D2UnitStrc;struct Object_1402019A0;
struct Path{unsigned short r0,x,r4,y;char gap8[8];int staticX,staticY;char gap18[0x68];float direction,newDirection;};
struct MissileData{unsigned short r0,r2,streamId,streamRange;short unknown8,activate;char gapC[4];short total,unknown12;float current;char gap18[0x18];int targetX,targetY;};
struct Seed{unsigned low,high;};struct Gfx;
struct Unit{int type,cls,id,mode;MissileData*data;char gap18[0x10];Seed seed;char gap30[8];Path*path;char gap40[0x28];unsigned short animSpeed;char gap6A[0xE];Gfx*gfx;char gap80[0xA4];unsigned flags;unsigned flagsEx;int castId;char gap130[0x8D];unsigned char version;};
struct Record_1401B7560{char prefix[0x84];int rangeCalc;char gap88[0xB8];short missileA,missileB,missileC;char gap146[0x4A];int calc0,calc1;char gap198[0x20];int params[8];};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs same actual Skills record fields range84/missile140/142/calc190/194.
int sub_00000001401B7730(Unit*,int*,int*); // 0x1401B7730
// iblis: differs actual Unit prefix identity, complete source-known target position API opaque.
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;unsigned unused48,unused4C;int frame,activate,attack,range,light;char gap64[4];int castId;char gap6C[4];int initializer,initArg;char payload78[0x20];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual standard spawn descriptor");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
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
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x140076480
int sub_0000000140200DF0(Unit*,int); // 0x140200DF0
inline int Type(Unit*u){if(!u)return 6;return u->type;}
inline unsigned Guid(Unit*u){if(!u)return ~0u;return static_cast<unsigned>(u->id);}
inline int*TargetXValue(Unit*u){if(Type(u)!=3||!u->data)return nullptr;return &u->data->targetX;}
inline int*TargetYValue(Unit*u){if(Type(u)!=3||!u->data)return nullptr;return &u->data->targetY;}
inline void TargetX(Unit*u,int v){auto p=TargetXValue(u);if(p)*p=v;}
inline void TargetY(Unit*u,int v){auto p=TargetYValue(u);if(p)*p=v;}
struct Level{char gap[0x1F8];int id;};struct DrlgRoom{char gap[0x90];Level*level;};struct Room{char gap[0x18];DrlgRoom*drlg;};
Room*UNITS_GetRoom(Unit*); // 0x14027EBF0
// iblis: differs same actual Unit/Room pointer identities and complete ordinary room-level chain.
inline int Town(Room*r){switch(r->drlg->level->id){case 1:case 40:case 75:case 103:case 109:return 1;default:return 0;}}
inline unsigned long long Random(Seed*s){unsigned long long n=0x6AC690C5ull*s->low+s->high;s->high=static_cast<unsigned>(n>>32);s->low=static_cast<unsigned>(n);return n;}
__forceinline unsigned Limited(Seed*s,int max){if(max<=0)return 0;if((max-1)&max)return static_cast<unsigned>(Random(s))%max;return static_cast<unsigned>(Random(s)&static_cast<unsigned>(max-1));}
inline void SetDirection(Unit*u,unsigned value){D2_ASSERT(u->type!=5);auto path=u->path;if(path){float direction=static_cast<float>(value&63u);path->direction=direction;path->newDirection=direction;}}
// Full primary Unknown004C9420.cpp227, alias004C97C0. Defined unsigned intermediates preserve observed32-bit products/field bits.
// 0x1401D46B0
int sub_00000001401D46B0(Unit*u,int id,int level){auto v=Version(u);auto room=UNITS_GetRoom(u);if(!room||Town(room))return 0;auto row=sub_000000014006CD90(v,id);if(!row)return 0;int missile=sub_0000000140200DF0(u,id);if(missile<0||missile>=Count(v))return 0;int radius=Evaluate(v,u,row->rangeCalc,id,level);if(radius<=0)return 0;int spacing=Evaluate(v,u,row->rangeCalc,id,1);if(spacing<=0)return 0;int radiusSq=static_cast<int>(static_cast<unsigned>(radius)*static_cast<unsigned>(radius));int range=static_cast<int>(2u*static_cast<unsigned>(radius)+1u);D2_ASSERT(u);int roll=Limited(&u->seed,18);int spacingSq=static_cast<int>(static_cast<unsigned>(spacing)*static_cast<unsigned>(spacing));int count=radiusSq/spacingSq/(roll+1);int x=X(u),y=Y(u);D2MissileStrc p={};p.flags=0x2001;p.owner=reinterpret_cast<D2UnitStrc*>(u);p.missile=missile;p.skill=id;p.level=level;for(int i=0;i<count;++i){int ox=static_cast<int>(Limited(&u->seed,range))-radius;int oy=static_cast<int>(Limited(&u->seed,range))-radius;int sum=static_cast<int>(static_cast<unsigned>(ox)*static_cast<unsigned>(ox)+static_cast<unsigned>(oy)*static_cast<unsigned>(oy));if(sum<radiusSq){p.x=static_cast<int>(static_cast<unsigned>(ox)+static_cast<unsigned>(x)+2u);p.y=static_cast<int>(static_cast<unsigned>(oy)+static_cast<unsigned>(y)+2u);auto made=reinterpret_cast<Unit*>(sub_00000001401316E0(&p,0));if(made)SetDirection(made,Limited(&u->seed,64));}}return 1;}
