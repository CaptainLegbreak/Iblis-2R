#include "D2Assert.h"
extern "C" void*memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
// Complete supplied SKILLS_CltCreateTargetMissile, Unknown_004DF4B0.cpp635..715.
// Validated ClientDo51 table identity; prior declaration-only source gate resolved.
struct D2UnitStrc;
struct DynamicPath{unsigned short a0,x,a4,y;char gap08[0x78];float direction,newDirection;};
struct StaticPath{char gap[0x10];int x,y;};
struct D2UnitStrc{int type;char gap04[0x34];union{DynamicPath*path;StaticPath*staticPath;};char gap40[0xE4];unsigned flags;char gap128[0x95];unsigned char version;};
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,tx,ty,gfx,velocity,skill,level,loops;char a48[0x20];int castId;char a6C[4];int initializer,arg,input9;char a7C[0x1C];};
struct Record_1401B7560{char gap[0x140];short missileA;};
struct Tables{char gap[0x1160];int missiles;};
struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
struct Room_140076480;struct Unit_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x0000000140076480
// Canonical opaque declaration retained. Independent source/current consumers prove same-pointer target Unit role.
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x00000001401316E0
unsigned char sub_0000000140281230(D2UnitStrc*,int,int); // 0x0000000140281230
extern const unsigned char gaDirection4[4]={49,31,17,0}; // 0x000000014171F934
extern const unsigned char gaDirection64To4[64]={ // 0x000000014171F8E0
0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,
1,1,1,1,1,1,1,1,1,2,2,2,2,2,2,2,
2,2,2,2,2,2,2,2,2,3,3,3,3,3,3,3,
3,3,3,3,3,3,3,3,3,0,0,0,0,0,0,0};
__forceinline Tables* GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
__forceinline int PathX(DynamicPath*p){D2_ASSERT(p);return p->x;}
__forceinline int PathY(DynamicPath*p){D2_ASSERT(p);return p->y;}
__forceinline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return PathX(u->path);return 0;}}
__forceinline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return PathY(u->path);return 0;}}
__forceinline DynamicPath* GetPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
__forceinline void SetDirection(DynamicPath*p,unsigned char d){if(p){unsigned char value=d&63;p->direction=float(value);p->newDirection=float(value);}}
// non-original equivalent standard abs spelling; known source operand is integer absolute value.
extern "C" int abs(int);
#pragma intrinsic(abs)
__forceinline int CLT_Abs(int v){return abs(v);}
// 0x00000001401C2C30
int SKILLS_CltCreateTargetMissile(D2UnitStrc*u,int id,int level){
 const unsigned char version=u?u->version:0;
 auto record=sub_000000014006CD90(version,id);if(!record)return 0;
 const int missile=record->missileA;
 if(missile<0||missile>=GetTables(version)->missiles)return 0;
 if(u)u->flags|=0x40;
 auto target=reinterpret_cast<D2UnitStrc*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)));
 if(!target)return 0;
 const int tx=X(target);const int ty=Y(target);const int x=X(u);const int y=Y(u);
 int endX=tx,endY=ty;int steps=4;
 if(CLT_Abs(tx-x)<CLT_Abs(ty-y)){
  endX=x;do{if(endX>tx)--endX;else if(endX<tx)++endX;}while(--steps>0);
 }else{
  endY=y;do{if(endY>ty)--endY;else if(endY<ty)++endY;}while(--steps>0);
 }
 D2MissileStrc p;memset(&p,0,sizeof p);p.flags=3;p.owner=u;p.tx=endX-x;p.ty=endY-y;p.x=x+p.tx/6-1;p.y=y+p.ty/6-1;p.skill=id;p.level=level;p.missile=missile;
 SetDirection(GetPath(u),gaDirection4[gaDirection64To4[sub_0000000140281230(u,endX,endY)&63]&3]);
 sub_00000001401316E0(&p,0);return 1;
}
