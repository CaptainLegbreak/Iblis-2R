#include "D2Assert.h"
struct D2UnitStrc;struct Object_1401B5340;
struct Path{unsigned short r0,x,r4,y;char gap8[8];int staticX,staticY;char gap18[0x68];float direction,newDirection;};
struct MissileData{unsigned short r0,r2,streamId,streamRange;short unknown8,activate;char gapC[4];short total,unknown12;float current;char gap18[0x18];int targetX,targetY;};
struct Seed{unsigned low,high;};struct Gfx;
struct Unit{int type,cls,id,mode;MissileData*data;char gap18[0x10];Seed seed;char gap30[8];Path*path;char gap40[0x28];unsigned short animSpeed;char gap6A[0xE];Gfx*gfx;char gap80[0xA4];unsigned flags;unsigned flagsEx;int castId;char gap130[0x8D];unsigned char version;};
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
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}
inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
__forceinline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return PathX(u->path);return 0;}}
__forceinline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return PathY(u->path);return 0;}}
struct Tables{char gap[0x1160];int missiles;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141D259C0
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
struct Vec3{int x,y,z;};struct Motion{unsigned flags;Vec3 a,b;char gap1C[0xC];Vec3 c;};struct Gfx{char gap[0x448];Motion*motion;};
inline Gfx*Graphics(Unit*u){if(!u)return nullptr;return u->gfx;}
inline Motion*GetMotion(Unit*u){auto g=Graphics(u);if(g)return g->motion;return nullptr;}
inline int Total(Unit*u){if(u->type==3&&u->data)return u->data->total;return 0;}
inline int ClampShort(int frame){int n=frame>-32768?frame:-32768;return n<32767?n:32767;}
inline void SetTotal(Unit*u,int frame){if(u->type==3&&u->data)u->data->total=static_cast<short>(ClampShort(frame));}
inline void Current(Unit*u,int frame){if(u->type==3&&u->data)u->data->current=static_cast<float>(static_cast<int>(static_cast<unsigned>(frame)*40u));}
inline void Activate(Unit*u,int frame){if(u->type==3&&u->data)u->data->activate=static_cast<short>(ClampShort(frame));}
struct Unit_140281A90;int sub_0000000140281A90(Unit_140281A90*,int,int); // 0x140281A90
struct Record_1400C5F30{char gap[0x5C];int params[2];};
Record_1400C5F30*sub_00000001400C5F30(unsigned char,int); // 0x1400C5F30
// iblis: differs actual Missile param5C/60 view of canonical460B record.
D2UnitStrc*sub_00000001401111A0(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x1401111A0
D2UnitStrc*sub_0000000140180C50(D2UnitStrc*,int,int,int,int); // 0x140180C50
int sub_0000000140236A20(D2UnitStrc*); // 0x140236A20
struct Mover_140225230;void sub_0000000140225230(Mover_140225230*,float); // 0x140225230
char*Events(); // 0x140244490
void Notify(char*,Unit*const*); // 0x14006E4A0
// iblis: differs actual generic local event payload here is Unit* value, no signature/body reconstruction.
__forceinline void Speed(Unit*u,int speed){speed=speed>0?speed:0;u->animSpeed=static_cast<unsigned short>(speed<32767?speed:32767);Unit*value=u;Notify(Events()+0x168,&value);}
inline unsigned char Direction(Unit*u){return static_cast<unsigned char>(sub_0000000140236A20(reinterpret_cast<D2UnitStrc*>(u)));}
__forceinline void Advance(Unit*u,int increment){int frames=Total(u);int n=static_cast<int>(static_cast<unsigned>(frames)+static_cast<unsigned>(increment));SetTotal(u,n);Current(u,n);Activate(u,static_cast<int>(static_cast<unsigned>(frames)-static_cast<unsigned>(increment)));u->flagsEx|=0x40000;}
// Complete primary SkillsMon.cpp957 formerly declaration-only alias004F0830; all target/source dependencies positive ordinary APIs.
// 0x1401B99F0
int sub_00000001401B99F0(Unit*u,int id,int level){auto v=Version(u);auto row=sub_0000000140067390(v,id);if(!row)return 0;int missile=row->missileB;auto r=sub_00000001400C5F30(v,missile);if(!r)return 0;int tx,ty;if(!sub_0000000140180A70(u,&tx,&ty))return 0;int distance=sub_0000000140281A90(reinterpret_cast<Unit_140281A90*>(u),tx,ty);if(distance<1)distance=1;int x=X(u),y=Y(u);int dx=100*(tx-x)/distance,dy=100*(ty-y)/distance;int step=r->params[0]<1?1:r->params[0];int frameStep=r->params[1]<1?1:r->params[1];int pos=step,count=0;while(pos<distance){auto made=reinterpret_cast<Unit*>(sub_00000001401111A0(reinterpret_cast<D2UnitStrc*>(u),missile,x+pos*dx/100,y+pos*dy/100,id,level,u->castId,0,0));if(made){unsigned char direction=Direction(u);D2_ASSERT(made->type!=5);D2_ASSERT(direction<64);sub_0000000140225230(reinterpret_cast<Mover_140225230*>(made->path),static_cast<float>(direction));Advance(made,count*frameStep);}pos+=step;++count;}int a=row->missileA;if(a>=0&&a<Count(v)){auto made=reinterpret_cast<Unit*>(sub_0000000140180C50(reinterpret_cast<D2UnitStrc*>(u),a,id,level,u->castId));if(!made)return 0;int speed=Evaluate(v,u,row->calc0,id,level);if(speed>0)Speed(made,speed);Advance(made,count*frameStep);}return 1;}
