#include "D2Assert.h"
struct D2UnitStrc;struct Object_1401B5340;
struct Path{unsigned short r0,x,r4,y;char gap8[8];int staticX,staticY;};
struct MissileData{unsigned short r0,r2,streamId,streamRange;char gap8[0x28];int targetX,targetY;};
struct Unit{int type,cls,id,mode;MissileData*data;char gap18[0x20];Path*path;char gap40[0xE4];unsigned flags;char gap128[4];int castId;char gap130[0x8D];unsigned char version;};
struct Record_1401B7560{char prefix[0x84];int rangeCalc;char gap88[0xB8];short missileA,missileB,missileC;char gap146[0x4A];int calc0,calc1;char gap198[0x20];int params[8];};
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
__forceinline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
struct Tables{char gap[0x1128];int missiles;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141D259C0
// iblis: differs actual16B slots/missileCount1160.
__forceinline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->missiles;}
struct Unit_14006C8A0;struct Room_14006C8A0;
Room_14006C8A0*sub_000000014006C8A0(Unit_14006C8A0*); // 0x14006C8A0
int sub_00000001401B4790(Unit*,int); // 0x1401B4790
inline int Type(Unit*u){if(!u)return 6;return u->type;}
inline unsigned Guid(Unit*u){if(!u)return ~0u;return static_cast<unsigned>(u->id);}
inline int*TargetXValue(Unit*u){if(Type(u)!=3||!u->data)return nullptr;return &u->data->targetX;}
inline int*TargetYValue(Unit*u){if(Type(u)!=3||!u->data)return nullptr;return &u->data->targetY;}
inline void TargetX(Unit*u,int v){auto p=TargetXValue(u);if(p)*p=v;}
inline void TargetY(Unit*u,int v){auto p=TargetYValue(u);if(p)*p=v;}
struct MissileRow{char gap[0x5C];int param[2];};
MissileRow*sub_00000001400C5F30(unsigned char,int); // 0x1400C5F30
// iblis: differs actual Missile record param5C/60 projection of same464? canonical full460B record.
extern const int g_ringX[];   // 0x00000001416307E0
extern const int g_ringY[];   // 0x00000001416303D0
// Non-original ordinary const-reference Max view retains signed source clamp boundary; both argument temporaries live through the full expression.
inline const int& Max(const int&a,const int&b){return a<b?b:a;}
// Full primary Unknown004DF4B0.cpp890, all three callback/factory2 inputs retained.
// 0x14017D8E0
int sub_000000014017D8E0(Unit*u,int id,int level){auto v=Version(u);auto row=sub_0000000140067390(v,id);if(!row)return 0;int missile=row->missileA;MissileRow*r=nullptr;if(missile>=0&&missile<Count(v))r=sub_00000001400C5F30(v,missile);if(!r)return 0;if(u)u->flags|=0x40;D2MissileStrc p={};p.flags=0x1F;p.owner=reinterpret_cast<D2UnitStrc*>(u);p.origin=reinterpret_cast<D2UnitStrc*>(u);p.missile=missile;p.x=X(u);p.y=Y(u);p.level=level;p.loops=Evaluate(v,u,row->calc0,id,level);p.velocity=static_cast<int>(static_cast<unsigned>(r->param[0])<<6);int step=Max(Evaluate(v,u,row->calc1,id,level),1);for(int i=0;i<16;i+=2){p.targetX=((int*)g_ringX)[i];p.targetY=((int*)g_ringY)[i];sub_0000000140110210(&p,0);}p.velocity=static_cast<int>(static_cast<unsigned>(r->param[1])<<6);if(step>1){for(int i=0;i<15;i+=step){p.targetX=((int*)g_ringX)[i+1];p.targetY=((int*)g_ringY)[i+1];sub_0000000140110210(&p,0);}}return 1;}
