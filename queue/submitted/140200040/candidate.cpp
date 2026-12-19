#include "D2Assert.h"
// Complete primary SkillDesc_004E1FF0.cpp1584/1613/1642, validated ClientDo67/68/69 source table prefix.
struct Unit{char a[0x124];unsigned flags;char b[0x95];unsigned char version;};
struct Record_1401B7560{char a[0x190];int calc;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
int sub_0000000140200DF0(Unit*,int); // 0x0000000140200DF0
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x00000001402C1610
int SKILLDESC_CreateMissileVolley(Unit*,int,int,int,int,int,int,int); // 0x00000001401FFB60
// Full primary SkillDesc.cpp3936 proves ordinary local missile fan creation/rotation/animation-speed role, opaque unchanged.
struct Tables{char a[0x1160];int count;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
// 0x0000000140200040
int SKILLDESC_CltDoMissileFanC(Unit*u,int id,int level){auto version=Version(u);auto row=sub_000000014006CD90(version,id);if(!row)return 0;const int missile=sub_0000000140200DF0(u,id);if(missile<0||missile>=GetTables(version)->count)return 0;if(u)u->flags|=0x40;const int count=sub_00000001402C1610(version,reinterpret_cast<Object_1402019A0*>(u),row->calc,id,level);if(count<=0)return 0;return SKILLDESC_CreateMissileVolley(u,count,missile,id,level,512,0,1);}
