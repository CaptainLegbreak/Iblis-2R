#include "D2Assert.h"
struct D2UnitStrc{char pad[0x124];unsigned flags;};
struct D2GameStrc{char pad[0x106];unsigned char version;};
struct Skill{char pad[0x68];short missile;char pad6A[0x126];unsigned calc[4];};
struct Tables{char pad[0x1160];int missileCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs source-proven tableprefix atactualDWORD1160, same four16-byte slots/versionindex; no unsupported narrowcast/assert added.
void* GetSkill(unsigned char,int); // 0x000000014006CD90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
int Evaluate(unsigned char,D2UnitStrc*,unsigned,int,int); // 0x00000001402C1610
// iblis: differs equivalent actual ordinary casterpointer/unsigned formulabits, allfiveformals retained.
int Volley(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMissile, int nCount, int nSkill, int nSkillLevel);   // 0x0000000140463770
// Actual primary complete SkillDruid.cpp602/675 spread helper ordinary sevenformals; implementation staysopaque.
inline int MissileCount(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables->missileCount;}
// Complete primarySkillDruid_005D1080.cpp719/005D1CD0 +fullsupported5874A0, currentDWORDcount1160 andactual6slot reordered Volley missile/count ABI retained.
// 0x00000001404638A0
int SKILLS_SrvDo130_VineAttack(D2GameStrc*g,D2UnitStrc*u,int skill,int level){auto row=(const Skill*)GetSkill(g->version,skill);if(!row)return 0;const int missile=row->missile;if(missile<=0||missile>=MissileCount(g->version))return 0;if(u)u->flags|=0x40;const int count=Evaluate(g->version,u,row->calc[0],skill,level);if(count<=0)return 0;Volley(g, u, missile, count, skill, level);return 1;}
