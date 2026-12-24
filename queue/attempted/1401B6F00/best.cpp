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
struct Tables{char gap[0x1160];int missiles;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141D259C0
// iblis: differs actual16B slots/missileCount1160.
__forceinline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->missiles;}
void*sub_000000014023B720(void*); // 0x14023B720
unsigned short sub_000000014022D2B0(unsigned char,unsigned); // 0x14022D2B0
__forceinline int WeaponClass(Unit*u){auto w=static_cast<Unit*>(sub_000000014023B720(u));if(w)return sub_000000014022D2B0(w->version,static_cast<unsigned>(w->cls));return 0;}
// Complete source Skills.cpp347/374, signed coordinate algorithms preserved.
__forceinline void Up(int*x,int*y){int n=*x**x+*y**y;if(n<4){*x*=4;*y*=4;n=*x**x+*y**y;}if(n<16){*x*=2;*y*=2;}}
__forceinline void Down(int*x,int*y){int ny=*y,nx=-*x;while(nx*nx+ny*ny>3){ny/=2;nx/=2;}*x=ny;*y=nx;}
// Full primary SkillsMon.cpp1614, validatedClientDo17.
// 0x1401B6F00
int sub_00000001401B6F00(Unit*u,int id,int level){if(u)u->flags|=0x40;auto v=Version(u);auto row=sub_0000000140067390(v,id);if(!row)return 0;int missile=row->missileA;if(WeaponClass(u)!=1){short b=row->missileB;if(b>=0)missile=b;}if(missile<0||missile>=Count(v))return 0;int count=Evaluate(v,u,row->calc0,id,level);int x,y;if(!sub_0000000140180A70(u,&x,&y))return 0;int dx=x-X(u),dy=y-Y(u);Up(&dx,&dy);Down(&dx,&dy);x-=dx*count/2;y-=dy*count/2;D2MissileStrc p={};p.flags=0x820;p.owner=reinterpret_cast<D2UnitStrc*>(u);p.origin=reinterpret_cast<D2UnitStrc*>(u);p.skill=id;p.level=level;p.missile=missile;p.activate=Evaluate(v,u,row->calc1,id,level);if(count>0){unsigned long long remaining=static_cast<unsigned>(count);do{p.targetX=x;p.targetY=y;sub_0000000140110210(&p,0);x+=dx;y+=dy;}while(--remaining);}return 1;}
