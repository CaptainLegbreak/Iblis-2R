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
__forceinline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
__forceinline int Evaluate(unsigned char v,Unit*u,int calc,int id,int level){return sub_000000014028D240(v,reinterpret_cast<Object_1401B5340*>(u),calc,id,level);}
__forceinline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
struct Tables{char gap[0x1128];int missiles;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141D259C0
// iblis: differs actual16B slots/missileCount1160.
__forceinline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->missiles;}
struct Unit_14006C8A0;struct Room_14006C8A0;
Room_14006C8A0*sub_000000014006C8A0(Unit_14006C8A0*); // 0x14006C8A0
int sub_00000001401B4790(Unit*,int); // 0x1401B4790
// non-original ordinary nullable Unit-type value boundary, same actual kind read.
__forceinline int Type(Unit*u){if(!u)return 6;return u->type;}
// non-original ordinary nullable field-address accessors for actual two current missile data fields.
__forceinline int*TargetXValue(Unit*u){if(Type(u)!=3||!u->data)return nullptr;return &u->data->targetX;}
__forceinline int*TargetYValue(Unit*u){if(Type(u)!=3||!u->data)return nullptr;return &u->data->targetY;}
__forceinline void TargetX(Unit*u,int value){auto p=TargetXValue(u);if(p)*p=value;}
__forceinline void TargetY(Unit*u,int value){auto p=TargetYValue(u);if(p)*p=value;}
// Full primary SkillDesc_004E1FF0.cpp1032, validatedClientDo18.
// 0x1401B7230
int sub_00000001401B7230(Unit*u,int id,int level){auto v=Version(u);if(!sub_0000000140067390(v,id))return 0;if(u)u->flags|=0x40;int x,y;if(!sub_0000000140180A70(u,&x,&y))return 0;int missile=sub_00000001401B4790(u,id);if(missile<0||missile>=Count(v))return 0;auto target=sub_000000014006C8A0(reinterpret_cast<Unit_14006C8A0*>(u));int originalX=x,originalY=y;D2MissileStrc p={};p.flags=0x20;p.owner=reinterpret_cast<D2UnitStrc*>(u);p.origin=reinterpret_cast<D2UnitStrc*>(u);p.target=reinterpret_cast<D2UnitStrc*>(target);p.targetX=originalX;p.targetY=originalY;p.skill=id;p.level=level;p.missile=missile;if(!target)p.flags=0x420;auto created=reinterpret_cast<Unit*>(sub_0000000140110210(&p,0));if(created){if(target)TargetX(created,1);else TargetX(created,2);short dx=static_cast<short>(originalX-X(u));short dy=static_cast<short>(originalY-Y(u));TargetY(created,static_cast<int>((static_cast<unsigned>(static_cast<int>(dy))<<16)+dx));}return 1;}
