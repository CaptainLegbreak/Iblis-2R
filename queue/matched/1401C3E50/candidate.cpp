#include "D2Assert.h"
struct D2UnitStrc;struct Object_1402019A0;
struct Path{unsigned short r0,x,r4,y;char gap8[8];int staticX,staticY;};
struct MissileData{unsigned short r0,r2,streamId,streamRange;char gap8[0x28];int targetX,targetY;};
struct Unit{int type,cls,id,mode;MissileData*data;char gap18[0x20];Path*path;char gap40[0xE4];unsigned flags;char gap128[4];int castId;char gap130[0x8D];unsigned char version;};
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
__forceinline int X(Unit*u){auto unit=u;switch(unit->type){case 2:case 4:case 5:return unit->path->staticX;default:if(unit->path)return unit->path->x;return 0;}}
__forceinline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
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
struct MissileRow{char gap[0x5C];int param[2];};
MissileRow*sub_00000001400DD730(unsigned char,int); // 0x1400DD730
// iblis: differs actual Missile record param5C/60 projection of same464? canonical full460B record.
extern "C" void*memcpy(void*,const void*,unsigned long long);
#pragma intrinsic(memcpy)
struct PointU_14028BD30{unsigned x,y;};struct PointI_14028BD30{int x,y;};struct Mover_14026C0B0;
void sub_000000014028BD30(PointU_14028BD30,PointU_14028BD30,PointI_14028BD30*,unsigned*); // 0x14028BD30
void sub_000000014026C0B0(Mover_14026C0B0*,float); // 0x14026C0B0
__forceinline void Direction(Path*p,int x,int y){PointU_14028BD30 to{(static_cast<unsigned>(x)<<16)+0x8000u,(static_cast<unsigned>(y)<<16)+0x8000u};PointU_14028BD30 from;memcpy(&from,p,sizeof(from));PointI_14028BD30 step;unsigned direction;sub_000000014028BD30(from,to,&step,&direction);sub_000000014026C0B0(reinterpret_cast<Mover_14026C0B0*>(p),static_cast<float>(static_cast<unsigned char>(direction)));}
int sub_000000014027DA70(D2UnitStrc*); // 0x14027DA70
int sub_000000014027DAD0(D2UnitStrc*); // 0x14027DAD0
// Actual matched first-point APIs consume Unit*, not Path*, and retain both real guards internally.
__forceinline void DirectionTo(Unit*u,int x,int y){D2_ASSERT(u->type!=5);if(u->path)Direction(u->path,x,y);}
// Full primary UNIT/PlrSkills.cpp1503 with current actor-kind assertion and ordinary pointer output setter.
// 0x1401C3E50
int sub_00000001401C3E50(Unit*u,int id,int level){auto v=Version(u);auto row=sub_000000014006CD90(v,id);if(!row)return 0;int missile=row->missileA;if(missile<0||missile>=Count(v))return 0;auto r=sub_00000001400DD730(v,missile);if(!r)return 0;if(u)u->flags|=0x40;D2MissileStrc p={};p.missile=missile;p.flags=3;p.owner=reinterpret_cast<D2UnitStrc*>(u);p.origin=reinterpret_cast<D2UnitStrc*>(u);p.x=X(u);p.y=Y(u);p.skill=id;p.level=level;p.loops=Evaluate(v,u,row->calc0,id,level);auto target=reinterpret_cast<Unit*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)));if(target){DirectionTo(u,X(target),Y(target));p.targetX=X(target)-X(u);p.targetY=Y(target)-Y(u);}else{p.targetX=sub_000000014027DA70(reinterpret_cast<D2UnitStrc*>(u))-X(u);p.targetY=sub_000000014027DAD0(reinterpret_cast<D2UnitStrc*>(u))-Y(u);}auto made=reinterpret_cast<Unit*>(sub_00000001401316E0(&p,0));if(made)TargetX(made,level);return 1;}


