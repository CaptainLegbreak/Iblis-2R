#include "D2Assert.h"
struct D2UnitStrc{char unknown0[0x124];unsigned flags;int unknown128,requestExtra;char unknown130[0x8D];unsigned char version;};
struct Record_1401B7560{char unknown0[0x140];short cltMissileA,cltMissileB;char unknown144[0x28];int cltCalc0;};
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x14006CD90
struct Tables{char unknown0[0x1160];int missileCount;};
struct D2DataTablesSlotStrc{Tables* tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x141E14C40
// iblis: differs same verified16B dataset slots; actual source GetMissilesTxtCount lowDWORD view at1160.
int sub_00000001401FA070(D2UnitStrc*,int,int,int,int); // 0x1401FA070
int SKILLSEMON_CreateMissileFan(D2UnitStrc*,int,int,int,int,int); // 0x1401F9F40
// Full actual SkillsEMon.cpp166 Request/fan138 ordinary projectile roles remain opaque;
// current Fan physical order count-before-skill and sixth extra field retained, no downstreambody work.
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
// non-original unsigned32 value view preserves actual extra-field bits/all-ones null sentinel at physical int call boundary.
inline unsigned Extra(D2UnitStrc*u){unsigned value=~0u;if(u)value=static_cast<unsigned>(u->requestExtra);return value;}
__forceinline int Count(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables->missileCount;}
// Full primary SkillsEMon.cpp183 CltMissileFan, actual source three inputs despite stale void callback cast.
// 0x1401FA1B0
int sub_00000001401FA1B0(D2UnitStrc*u,int skill,int level){auto version=Version(u);auto record=sub_000000014006CD90(version,skill);if(!record)return 0;if(u)u->flags|=0x40;int missileA=record->cltMissileA;if(missileA>=0&&missileA<Count(version))sub_00000001401FA070(u,missileA,skill,level,0);int missileB=record->cltMissileB;if(missileB>=0&&missileB<Count(version)){int count=sub_00000001402C1610(version,reinterpret_cast<Object_1402019A0*>(u),record->cltCalc0,skill,level);SKILLSEMON_CreateMissileFan(u,missileB,count,skill,level,Extra(u));}return 1;}


