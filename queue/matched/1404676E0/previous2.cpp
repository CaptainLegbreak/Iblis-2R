#include "D2Assert.h"
struct Unit{char pad[0x124];unsigned flags;};
struct Game{char pad[0x106];unsigned char version;};
struct Skill{char pad[0x190];unsigned calc[4];};
struct Tables{char pad[0x1160];int missileCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs source-proven tableprefix atactualDWORD1160, same four16-byte slots/versionindex; no unsupported narrowcast/assert added.
void* GetSkill(unsigned char,int); // 0x000000014006CD90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
int Progressive(Unit*,int); // 0x00000001404495E0
int Evaluate(unsigned char,Unit*,unsigned,int,int); // 0x00000001402C1610
// iblis: differs equivalent actual ordinary casterpointer/unsigned formulabits, allfiveformals retained.
int Spread(Game*,Unit*,int,int,int,int,int); // 0x00000001404673E0
// Actual primary complete SkillDruid.cpp602/675 spread helper ordinary sevenformals; implementation staysopaque.
inline int MissileCount(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables->missileCount;}
// Complete primarySkillDruid.cpp751 +fullsupported5772D0. Retail95032 ordinary countgetter nowDWORD1160 vs93847QWORDnarrow1128; retain actualversionassert, no obsolete missing ID/narrowassert invented.
// 0x00000001404676E0
int SKILLS_SrvDo118_Twister_Tornado(Game*g,Unit*u,int skill,int level){auto row=(const Skill*)GetSkill(g->version,skill);if(!row)return 0;const int missile=Progressive(u,skill);if(missile<0||missile>=MissileCount(g->version))return 0;if(u)u->flags|=0x40;const int count=Evaluate(g->version,u,row->calc[0],skill,level);if(count<=0)return 0;return Spread(g,u,count,missile,skill,level,0);}
