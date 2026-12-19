#include "D2Assert.h"
struct D2UnitStrc;struct Object_1402019A0;
struct Path{unsigned short r0,x,r4,y;char gap8[8];int staticX,staticY;};
struct MissileData{unsigned short r0,r2,streamId,streamRange;char gap8[0x28];int targetX,targetY;};
struct Unit{int type,cls,id,mode;MissileData*data;char gap18[0x20];Path*path;char gap40[0xE4];unsigned flags;char gap128[0x95];unsigned char version;};
struct Record_1401B7560{char prefix[0x84];int rangeCalc;char gap88[0xB8];short missileA,missileB;char gap144[0x4C];int calc0,calc1;char gap198[0x20];int params[8];};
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
__forceinline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
struct Tables{char gap[0x1160];int missiles;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141E14C40
// iblis: differs actual16B slots/missileCount1160.
__forceinline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->missiles;}
struct Unit_140076480;struct Room_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x140076480
int sub_0000000140200DF0(Unit*,int); // 0x140200DF0
// Full primary SkillDesc_004E1FF0.cpp1095; modern observed initializer mode1 replaces classic callback pointer, no downstream factory reconstruction.
// 0x1401F7EF0
int sub_00000001401F7EF0(Unit*u,int id,int level){auto v=Version(u);auto row=sub_000000014006CD90(v,id);if(!row)return 0;auto target=reinterpret_cast<Unit*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)));if(!target)return 0;int missile=sub_0000000140200DF0(u,id);if(missile<0||missile>=Count(v))return 0;int targetX=X(target),targetY=Y(target);int mirrorX=2*targetX-X(u),mirrorY=2*targetY-Y(u);int count=Evaluate(v,u,row->calc0,id,level);D2MissileStrc p={};p.x=targetX;p.y=targetY;p.targetX=mirrorX;p.targetY=mirrorY;p.flags=0x21;p.owner=reinterpret_cast<D2UnitStrc*>(u);p.skill=id;p.level=level;p.missile=missile;p.initializer=1;for(int i=0;i<count;++i){p.initArg=i;sub_00000001401316E0(&p,0);}return 1;}
