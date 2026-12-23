#include "D2Assert.h"
struct D2UnitStrc{char unknown0[0x1BD];unsigned char version;};
struct Record_1401B7560{char unknown0[0x144];short cltMissileC;};
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x14006CD90
struct Tables{char unknown0[0x1160];int missileCount;};
struct D2DataTablesSlotStrc{Tables* tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x141E14C40
// iblis: differs same verified16B dataset slots; actual source GetMissilesTxtCount lowDWORD view at1160.
int sub_00000001401FC750(D2UnitStrc*,int,int,int); // 0x1401FC750
// Source-known SpawnMissileTowardTarget role from full primary SkillDesc1567 four-input call; opaque body unchanged.
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline int Count(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables->missileCount;}
// Full SkillDesc_004E1FF0.cpp1567; modern record getter/dataset context as independently verified06CD90.
// 0x1401FC9A0
int sub_00000001401FC9A0(D2UnitStrc*u,int skill,int level){auto version=Version(u);auto record=sub_000000014006CD90(version,skill);if(record){int missile=record->cltMissileC;if(missile>=0&&missile<Count(version))return sub_00000001401FC750(u,skill,level,missile);}return 0;}
