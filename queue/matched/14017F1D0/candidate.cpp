#include "D2Assert.h"
struct D2UnitStrc{char unknown0[0x12C];int requestExtra;char unknown130[0x8D];unsigned char version;};
struct Record_1401B7560{char unknown0[0x140];short cltMissileA;};
Record_1401B7560* sub_0000000140067390(unsigned char,int); // 0x140067390
struct Tables{char unknown0[0x1128];int missileCount;};
struct D2DataTablesSlotStrc{Tables* tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x141D259C0
D2UnitStrc*sub_0000000140180B80(D2UnitStrc*u,int missile,int skill,int level,int castId);   // 0x0000000140180B80
// Same actual five-slot RequestAtTarget ABI as matched10CB30; modern unit12C value forwarded unchanged, semantic name unrecovered.
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline int Count(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables->missileCount;}
// Full SkillsMon.cpp554; actual current fifth request slot retained, opaque request body unchanged.
// non-original unsigned32 value view preserves the actual extra-field bits and all-ones null sentinel; physical signed call receives identical low32 bits.
inline unsigned Extra(D2UnitStrc*u){unsigned value=~0u;if(u)value=static_cast<unsigned>(u->requestExtra);return value;}
// 0x14017F1D0
int sub_000000014017F1D0(D2UnitStrc*u,int skill,int level){auto version=Version(u);auto record=sub_0000000140067390(version,skill);if(!record)return 0;int missile=record->cltMissileA;if(missile>=0&&missile<Count(version)){sub_0000000140180B80(u, missile, skill, level, Extra(u));return 1;}return 0;}
