#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Path{unsigned short z,x,z4,y;char a[8];int staticX,staticY;};
struct MonsterData{char prefix[0x12];unsigned char component10,component11;};
struct D2UnitStrc{int type;char a4[0xC];MonsterData*data;char a18[0x20];Path*path;char a40[0xE4];unsigned flags;char a128[4];int extra;char a130[0x8D];unsigned char version;};
struct Record_1401B7560{char a[0x24];unsigned flags;char b[0x118];short missile;};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x140067390
struct Record_1400C5F30;Record_1400C5F30*sub_00000001400C5F30(unsigned char,int); // 0x1400C5F30
struct Unit;struct Unit_140067500;
Unit*sub_0000000140067500(Unit_140067500*); // 0x140067500
struct CoordsUnit;
int sub_0000000140180A70(CoordsUnit*,int*,int*); // 0x140180A70
// iblis: differs same verified unit-prefix input, separate opaque type declaration retains layout independence.
void sub_0000000140180B80(D2UnitStrc*,int,int,int,int); // 0x140180B80
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"verified spawn descriptor");
void*sub_0000000140110210(D2MissileStrc*,int); // 0x140110210
struct Tables{char a[0x1160];int count;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141D259C0
// iblis: differs established actual16B slots and missile-count DWORD projection.
__forceinline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
__forceinline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
__forceinline unsigned char Component(D2UnitStrc*u){if(u&&u->type==1&&u->data)return u->data->component11;return 0;}
__forceinline int Extra(D2UnitStrc*u){if(!u)return -1;return u->extra;}
// Complete primary Client/UNIT/Missile.cpp2639 OffsetRequest, specialized only by actual constant-zero caller arguments.
__forceinline void Offset(D2UnitStrc*u,int missile,int id,int level){int tx=0,ty=0;if(!u)return;const int castId=u->extra;auto owner=u;if(u->type!=0&&u->type!=1){owner=reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(u)));if(!owner)return;}if(!sub_0000000140180A70(reinterpret_cast<CoordsUnit*>(u),&tx,&ty))return;if(!tx||!ty)return;D2MissileStrc p;memset(&p,0,sizeof(p));p.flags=0x521;p.owner=owner;p.x=X(u);p.y=Y(u);p.targetX=tx;p.targetY=ty;p.gfx=30;p.skill=id;p.level=level;p.castId=castId;p.missile=missile;sub_0000000140110210(&p,0);}
// Complete primary SkillDesc_004E1FF0.cpp185/229 ComponentMissile. All current APIs source-known and opaque; no downstream implementation.
// 0x14017FEC0
int sub_000000014017FEC0(D2UnitStrc*u,int id,int level){auto v=Version(u);auto row=sub_0000000140067390(v,id);if(!row)return 0;int missile=row->missile;if(missile<0||missile>=GetTables(v)->count)return 0;missile+=Component(u);if(missile>=GetTables(v)->count)return 0;if(sub_00000001400C5F30(v,missile)){if(u)u->flags|=0x40;if(row->flags&2)Offset(u,missile,id,level);else sub_0000000140180B80(u,missile,id,level,Extra(u));return 1;}return 0;}



