#include "D2Assert.h"
struct D2UnitStrc{char unknown0[0x1BD];unsigned char version;};
struct Record_1401B7560{char unknown0[0x164];short prgSound;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
int sub_0000000140200DF0(D2UnitStrc*,int); // 0x140200DF0
void sub_000000014010F530(int,void*,void*,void*,bool); // 0x14010F530
// Exact existing API declarations from matched2008B0/173040; GetCltMissileId and sound stayopaque.
struct Tables{char unknown0[0x1160];int missileCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x141E14C40
// iblis: differs same verified16B slots; actual lowDWORD GetMissilesTxtCount view.
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->missileCount;}
// Full primary SkillDesc_004E1FF0.cpp1326 callback identity independently anchored by validated Start46.
// Current retail version returns after sound; its complete own-target flow has no legacy tail CreateMissileToTarget call.
// This is an explicit current-version behavior delta, not a claim of empty callee/LTCG elision; no callee body inspected/stubbed.
// 0x1401F9840
int sub_00000001401F9840(D2UnitStrc*u,int skill,int level){auto version=Version(u);auto record=sub_000000014006CD90(version,skill);if(!record)return 0;int missile=sub_0000000140200DF0(u,skill);if(missile<0||missile>=Count(version))return 0;const short sound=record->prgSound;if(sound>0)sub_000000014010F530(sound,nullptr,nullptr,nullptr,false);return 1;}
