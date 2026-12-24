#include "D2Assert.h"
struct D2UnitStrc;struct Object_1401B5340;
struct Path{unsigned short r0,x,r4,y;char gap8[8];int staticX,staticY;};
struct MissileData{unsigned short r0,r2,streamId,streamRange;char gap8[0x28];int targetX,targetY;};
struct Unit{int type,cls,id,mode;MissileData*data;char gap18[0x20];Path*path;char gap40[0xE4];unsigned flags;char gap128[0x95];unsigned char version;};
struct Record_1401B7560{char prefix[0x84];int rangeCalc;char gap88[0xB8];short missileA,missileB;char gap144[0x4C];int calc0,calc1;};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x140067390
// iblis: differs same actual Skills record fields range84/missile140/142/calc190/194.
int sub_0000000140180A70(Unit*,int*,int*); // 0x140180A70
// iblis: differs actual Unit prefix identity, complete source-known target position API opaque.
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x14028D240
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;unsigned unused48,unused4C;int frame,activate,attack,range,light;char gap64[4];int castId;char gap6C[4];int initializer,initArg;char payload78[0x20];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual standard spawn descriptor");
void*sub_0000000140110210(D2MissileStrc*,int); // 0x140110210
// Known modern local CreateClientMissile API, observed second zero input preserved.
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline int Evaluate(unsigned char v,Unit*u,int calc,int id,int level){return sub_000000014028D240(v,reinterpret_cast<Object_1401B5340*>(u),calc,id,level);}
// Full primary SkillsMon.cpp1334 StreamFromTarget, validatedClientDo8.
// non-original ordinary nullable Unit-type value boundary; preserves actual same type test/read.
inline int Type(Unit*u){if(!u)return 6;return u->type;}
inline void Stream(Unit*u,int id){if(Type(u)==3&&u->data)u->data->streamId=id;}
inline void Range(Unit*u,short range){if(Type(u)==3&&u->data)u->data->streamRange=range;}
// 0x1401B5450
int sub_00000001401B5450(Unit*u,int id,int level){auto v=Version(u);auto row=sub_0000000140067390(v,id);if(!row)return 0;int x,y;if(!sub_0000000140180A70(u,&x,&y))return 0;int missile=row->missileA;if(missile<0||row->missileB<0)return 0;int range=Evaluate(v,u,row->rangeCalc,id,level);D2MissileStrc p={};p.flags=1;p.owner=reinterpret_cast<D2UnitStrc*>(u);p.x=x;p.y=y;p.skill=id;p.level=level;p.missile=missile;auto created=reinterpret_cast<Unit*>(sub_0000000140110210(&p,0));if(created){Stream(created,row->missileB);Range(created,static_cast<short>(range));}return 1;}
