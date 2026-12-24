#include "D2Assert.h"
struct D2UnitStrc{char unknown0[0x1BD];unsigned char version;};
struct Record_1401B7560{char unknown0[0x164];short prgSound;};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x140067390
int sub_00000001401B4790(D2UnitStrc*,int); // 0x1401B4790
void sub_00000001400F0180(int,void*,void*,void*,bool); // 0x1400F0180
// Exact existing API declarations from matched2008B0/173040; GetCltMissileId and sound stayopaque.
struct Tables{char unknown0[0x1128];int missileCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x141D259C0
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->missileCount;}
// Full primary SkillDesc_004E1FF0.cpp1326 callback identity independently anchored by validated Start46.
// Current retail version returns after sound; its complete own-target flow has no legacy tail CreateMissileToTarget call.
// This is an explicit current-version behavior delta, not a claim of empty callee/LTCG elision; no callee body inspected/stubbed.
// 0x1401B8E40
int sub_00000001401B8E40(D2UnitStrc*u,int skill,int level){auto version=Version(u);auto record=sub_0000000140067390(version,skill);if(!record)return 0;int missile=sub_00000001401B4790(u,skill);if(missile<0||missile>=Count(version))return 0;const short sound=record->prgSound;if(sound>0)sub_00000001400F0180(sound,nullptr,nullptr,nullptr,false);return 1;}
