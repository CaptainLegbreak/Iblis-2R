#include "D2Assert.h"
// Full SkillDesc_004E1FF0.cpp544 FirstMissile, validatedDo29 (same modern address as27, no extra classic27 formula/body assumption).
struct Unit{char prefix[0x124];unsigned flags;char gap128[4];int castId;char gap130[0x8D];unsigned char version;};
struct Record_1401B7560;
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x140067390
int sub_00000001401B4790(Unit*,int); // 0x1401B4790
struct D2UnitStrc;
D2UnitStrc*sub_0000000140180B80(D2UnitStrc*,int,int,int,int); // 0x140180B80
// iblis: differs complete primary AUTOMAP_RequestAtTarget returns a Unit pointer, actual caller TESTs RAX; older void declarations discard the real result. All five actual slots retained, helper opaque.
struct Tables{char prefix[0x1128];int missiles;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141D259C0
// iblis: differs actual16B dataset slots/count1160.
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
__forceinline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->missiles;}
inline unsigned Extra(Unit*u){unsigned value=~0u;if(u)value=static_cast<unsigned>(u->castId);return value;}
// 0x14017AC20
int sub_000000014017AC20(Unit*u,int id,int level){auto v=Version(u);if(!sub_0000000140067390(v,id))return 0;int missile=sub_00000001401B4790(u,id);if(missile<0||missile>=Count(v))return 0;if(u)u->flags|=0x40;auto created=sub_0000000140180B80(reinterpret_cast<D2UnitStrc*>(u),missile,id,level,Extra(u));if(!created)return 0;return 1;}
