#include "D2Assert.h"
// Complete primary SkillDesc_004E1FF0.cpp1584/1613/1642, validated ClientDo67/68/69 source table prefix.
struct Unit{char a[0x124];unsigned flags;char b[0x95];unsigned char version;};
struct Record_1401B7560{char a[0x190];int calc;};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x0000000140067390
int sub_00000001401B4790(Unit*,int); // 0x00000001401B4790
struct Object_1401B5340;
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x000000014028D240
int SKILLDESC_CreateMissileVolley(Unit*,int,int,int,int,int,int,int); // 0x00000001401BEE50
// Full primary SkillDesc.cpp3936 proves ordinary local missile fan creation/rotation/animation-speed role, opaque unchanged.
struct Tables{char a[0x1128];int count;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
// 0x00000001401BF330
int SKILLDESC_CltDoMissileFanC(Unit*u,int id,int level){auto version=Version(u);auto row=sub_0000000140067390(version,id);if(!row)return 0;const int missile=sub_00000001401B4790(u,id);if(missile<0||missile>=GetTables(version)->count)return 0;if(u)u->flags|=0x40;const int count=sub_000000014028D240(version,reinterpret_cast<Object_1401B5340*>(u),row->calc,id,level);if(count<=0)return 0;return SKILLDESC_CreateMissileVolley(u,count,missile,id,level,512,0,1);}
