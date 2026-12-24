#include "D2Assert.h"
extern "C" void* __cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct DynamicPath{unsigned short u0,x,u4,y;};struct StaticPath{char a[0x10];int x,y;};
struct D2UnitStrc{int type,cls,id,mode;void*data;char a18[0x20];union{DynamicPath*dynamicPath;StaticPath*staticPath;};char a40[0x48];void*stats;char a90[0x94];unsigned flags;int a128,owner;char a130[0x8D];unsigned char version;};
struct Record_1401B7560{char a[0x24];unsigned flags;char a28[0x5C];int auraRange;char a88[0xB8];short missileA,missileB;char a144[0x78];int paramTwo;};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x0000000140067390
struct Object_1401B5340;
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x000000014028D240
int sub_0000000140180A70(D2UnitStrc*,int*,int*); // 0x0000000140180A70
// iblis: differs same proved actual Unit prefix as canonical target-position helper.
struct Tables{char a[0x1160];int missileCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline int Owner(D2UnitStrc*u){if(!u)return -1;return u->owner;}
inline int PathX(DynamicPath*p){D2_ASSERT(p);return p->x;}inline int PathY(DynamicPath*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->dynamicPath)return PathX(u->dynamicPath);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->dynamicPath)return PathY(u->dynamicPath);return 0;}}
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual descriptor extent");
void*sub_0000000140110210(D2MissileStrc*,int); // 0x0000000140110210
// Known opaque local client missile factory; both modern inputs retained.
struct Record_1400DD5D0;struct Owner_14020BB70;struct Info_14020BB70;
Record_1400DD5D0*sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int sub_000000014020BB70(Owner_14020BB70*,int,Info_14020BB70*); // 0x000000014020BB70
int sub_000000014020E7C0(D2UnitStrc*,int,unsigned short); // 0x000000014020E7C0
void*sub_000000014023B720(void*); // 0x000000014023B720
unsigned short sub_000000014022D2B0(unsigned char,unsigned); // 0x000000014022D2B0
struct Record_1400C5F30;Record_1400C5F30*sub_00000001400C5F30(unsigned char,int); // 0x00000001400C5F30
struct Unit_140067500;struct Unit;
Unit*sub_0000000140067500(Unit_140067500*); // 0x0000000140067500
void sub_0000000140180B80(D2UnitStrc*,int,int,int,int); // 0x0000000140180B80
// iblis: differs same actual Unit prefix as canonical request helper. Current five-slot request includes real ownerGUID, unchanged opaque body.
inline int TotalMagic(D2UnitStrc*u){auto stats=u->stats;if(!stats)return 0;auto record=sub_00000001400DD5D0(Version(u),157);if(!record)return 0;return sub_000000014020BB70(reinterpret_cast<Owner_14020BB70*>(stats),157<<16,reinterpret_cast<Info_14020BB70*>(record));}
// Full primary Common/Skills4224, current class1 uses total magic stat; ordinary other branches use actual Bonus getter. Modern weapon retrieval is known opaque one-input API2826C0, not a fabricated dropped classic flag.
inline int WeaponMissile(D2UnitStrc*u,int*level){if(!u)return 0;if(u->type!=0){int value=sub_000000014020E7C0(u,157,0);if(value>0){if(level)*level=value;return 27;}value=sub_000000014020E7C0(u,158,0);if(value>0){if(level)*level=value;return 41;}return 0;}auto weapon=static_cast<D2UnitStrc*>(sub_000000014023B720(u));int weaponClass=weapon?sub_000000014022D2B0(Version(weapon),unsigned(weapon->cls)):0;if(weaponClass==1){int value=TotalMagic(u);if(value>0){if(level)*level=value;return 27;}value=sub_000000014020E7C0(u,158,0);if(value>0){if(level)*level=value;return 41;}return 0;}else if(weaponClass==7){int value=sub_000000014020E7C0(u,157,0);if(value>0){if(level)*level=value;return 27;}value=sub_000000014020E7C0(u,158,0);if(value>0){if(level)*level=value;return 41;}return 31;}return -1;}
// Full ordinary Missile.cpp2639 offset request, current castID/152B descriptor additions. Owner/target APIs remain opaque unchanged; no network implementation.
inline void OffsetRequest(D2UnitStrc*u,int missile,int id,int level){int x=0,y=0;if(!u)return;auto owner=u;int castId=Owner(u);if(u->type!=0&&u->type!=1){owner=reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(u)));if(!owner)return;}if(!sub_0000000140180A70(u,&x,&y))return;if(!x||!y)return;D2MissileStrc p;memset(&p,0,sizeof(p));p.flags=0x521;p.owner=owner;p.x=X(u);p.y=Y(u);p.targetX=x;p.targetY=y;p.gfx=30;p.skill=id;p.level=level;p.castId=castId;p.missile=missile;sub_0000000140110210(&p,0);}
// Full primary SkillDesc_004E1FF0.cpp287 with complete source-known inlined WeaponMissile and OffsetRequest.
// 0x0000000140180170
int SKILLDESC_CltDoWeaponOrSkillMissile(D2UnitStrc*u,int id,int level){auto v=Version(u);auto row=sub_0000000140067390(v,id);if(!row)return 0;if(u)u->flags|=0x40;const int missile=WeaponMissile(u,&level);if(missile&&missile!=31){if(sub_00000001400C5F30(v,missile)){sub_0000000140180B80(u,missile,id,level,Owner(u));return 1;}return 0;}const int clt=row->missileA;if(clt<0||clt>=GetTables(v)->missileCount||!sub_00000001400C5F30(v,clt))return 0;if(row->flags&2)OffsetRequest(u,clt,id,level);else sub_0000000140180B80(u,clt,id,level,Owner(u));return 1;}
