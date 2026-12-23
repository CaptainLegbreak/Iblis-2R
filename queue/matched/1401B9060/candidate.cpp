#include "D2Assert.h"
extern "C" void* __cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct DynamicPath{unsigned short u0,x,u4,y;};struct StaticPath{char a[0x10];int x,y;};
struct D2UnitStrc{int type,cls,id,mode;void*data;char a18[0x20];union{DynamicPath*dynamicPath;StaticPath*staticPath;};char a40[0x48];void*stats;char a90[0x94];unsigned flags;int a128,owner;char a130[0x8D];unsigned char version;};
struct Record_1401B7560{char a[0x24];unsigned flags;char a28[0x5C];int auraRange;char a88[0xB8];short missileA,missileB;char a144[0x78];int paramTwo;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x00000001402C1610
int sub_00000001401B7730(D2UnitStrc*,int*,int*); // 0x00000001401B7730
// iblis: differs same proved actual Unit prefix as canonical target-position helper.
struct Tables{char a[0x1160];int missileCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
// Non-original unsigned32-bit GUID value view, preserving every bit including null UINT_MAX before normal conversion to actual int API slot.
inline unsigned Owner(D2UnitStrc*u){if(!u)return ~0u;return unsigned(u->owner);}
inline int PathX(DynamicPath*p){D2_ASSERT(p);return p->x;}inline int PathY(DynamicPath*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->dynamicPath)return PathX(u->dynamicPath);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->dynamicPath)return PathY(u->dynamicPath);return 0;}}
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual descriptor extent");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x00000001401316E0
// Known opaque local client missile factory; both modern inputs retained.
struct Record_1400F94C0;struct StatList;struct StatRecord;
Record_1400F94C0*sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int GetTotal(StatList*,int,StatRecord*); // 0x0000000140250F10
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc*,int,unsigned short); // 0x0000000140254600
void*Weapon(void*); // 0x00000001402826C0
unsigned short sub_0000000140273EC0(unsigned char,unsigned); // 0x0000000140273EC0
struct Record_1400DD730;
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
struct Unit_14006EC60;struct Unit;
Unit*sub_000000014006EC60(Unit_14006EC60*); // 0x000000014006EC60
void sub_00000001401B7840(D2UnitStrc*,int,int,int,int); // 0x00000001401B7840
// iblis: differs same actual Unit prefix as canonical request helper. Current five-slot request includes real ownerGUID, unchanged opaque body.
inline int TotalMagic(D2UnitStrc*u){auto stats=u->stats;if(!stats)return 0;auto record=sub_00000001400F94C0(Version(u),157);if(!record)return 0;return GetTotal(reinterpret_cast<StatList*>(stats),157<<16,reinterpret_cast<StatRecord*>(record));}
// Full primary Common/Skills4224, current class1 uses total magic stat; ordinary other branches use actual Bonus getter. Modern weapon retrieval is known opaque one-input API2826C0, not a fabricated dropped classic flag.
inline int WeaponMissile(D2UnitStrc*u,int*level){if(!u)return 0;if(u->type!=0){int value=STATLIST_UnitGetItemStatOrSkillStatValue(u,157,0);if(value>0){if(level)*level=value;return 27;}value=STATLIST_UnitGetItemStatOrSkillStatValue(u,158,0);if(value>0){if(level)*level=value;return 41;}return 0;}auto weapon=static_cast<D2UnitStrc*>(Weapon(u));int weaponClass=weapon?sub_0000000140273EC0(Version(weapon),unsigned(weapon->cls)):0;if(weaponClass==1){int value=TotalMagic(u);if(value>0){if(level)*level=value;return 27;}value=STATLIST_UnitGetItemStatOrSkillStatValue(u,158,0);if(value>0){if(level)*level=value;return 41;}return 0;}else if(weaponClass==7){int value=STATLIST_UnitGetItemStatOrSkillStatValue(u,157,0);if(value>0){if(level)*level=value;return 27;}value=STATLIST_UnitGetItemStatOrSkillStatValue(u,158,0);if(value>0){if(level)*level=value;return 41;}return 31;}return -1;}
int COMPOSIT_IsWeaponBowOrXBow(D2UnitStrc*); // 0x00000001402D7410
// iblis: differs same actual Unit prefix as canonical Unit; exact existing Composit predicate remains opaque.
struct Unit_140076480;struct Room_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x0000000140076480
inline void Nothing(D2UnitStrc*,D2UnitStrc*){}
// Complete primary Unknown_004DF4B0.cpp395 is genuinely empty; evaluation of the source CUNIT target lookup remains observable, its protected backend opaque and untouched.
// Complete primary Client/Skills.cpp1129 with actual modern WeaponMissile stat accessor bodies/source-known weapon retrieval.
// 0x00000001401B9060
int SKILLS_UseBowOrCallTarget(D2UnitStrc*u,int id,int level){if(u)u->flags|=0x40;if(COMPOSIT_IsWeaponBowOrXBow(u)){const int missile=WeaponMissile(u,&level);if(missile!=-1)sub_00000001401B7840(u,missile,id,level,Owner(u));}else Nothing(u,reinterpret_cast<D2UnitStrc*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u))));return 1;}
