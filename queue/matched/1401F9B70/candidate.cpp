#include "D2Assert.h"
struct DynamicPath{unsigned short u0,x,u4,y;};
struct StaticPath{char unknown0[0x10];int x,y;};
struct D2UnitStrc{int type;char unknown4[0x34];union{DynamicPath*dynamicPath;StaticPath*staticPath;};char unknown40[0xE4];unsigned flags;int unknown128,requestExtra;char unknown130[0x8D];unsigned char version;};
struct Record_1401B7560{char unknown0[0x140];short cltMissileA;};
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x14006CD90
struct Tables{char unknown0[0x1160];int missileCount;};
struct D2DataTablesSlotStrc{Tables* tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x141E14C40
// iblis: differs same verified16B dataset slots; actual source GetMissilesTxtCount lowDWORD view at1160.
D2UnitStrc*sub_0000000140132740(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x140132740
// Full primary SubmitMissileRequest role; actual modern context plus two zero slots retained, no downstreambody work.
inline int PathX(DynamicPath*p){D2_ASSERT(p);return p->x;}
inline int PathY(DynamicPath*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->dynamicPath)return PathX(u->dynamicPath);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->dynamicPath)return PathY(u->dynamicPath);return 0;}}inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
// non-original unsigned32 value view preserves actual extra-field bits/all-ones null sentinel at physical int call boundary.
inline unsigned Extra(D2UnitStrc*u){unsigned value=~0u;if(u)value=static_cast<unsigned>(u->requestExtra);return value;}
inline int Count(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables->missileCount;}
// Full primary SkillsMon.cpp913 RequestMissile; actual three incoming and nine outgoing slots retained.
// 0x1401F9B70
int sub_00000001401F9B70(D2UnitStrc*u,int skill,int level){auto version=Version(u);auto record=sub_000000014006CD90(version,skill);if(!record)return 0;int missile=record->cltMissileA;if(missile>=0&&missile<Count(version))sub_0000000140132740(u,missile,X(u),Y(u),skill,level,Extra(u),0,0);return 1;}

