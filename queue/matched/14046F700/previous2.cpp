#include "D2Assert.h"
struct Unit{char gap[0x124];unsigned flags,flagsEx;int context;};
struct Game{char gap[0x106];unsigned char version;};
struct Tables{char gap[0x1160];int missileCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs actual sixteen-byte slots and source-known current DWORD count1160.
void* GetSkill(unsigned char,int); // 0x000000014006CD90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
int Progressive(Unit*,int); // 0x00000001404495E0
void Ring(Game*,Unit*,Unit*,int,int,int,int,int); // 0x00000001403B4880
int Warcry(Game*,Unit*,Unit*,int,int); // 0x000000014046F4F0
// Full primary SkillBar431 BasicShout and supported567500, ordinary full five-formal ApplyWarcryStats role.
inline int MissileCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->missileCount;}
// Non-original unsigned low32 context view preserves identical nullable context bits.
inline unsigned Context(Unit*u){if(!u)return ~0u;return u->context;}
// Current count is DWORD1160; previous-build QWORD NarrowCast and missile-ID assert are absent in95032. Real version assert retained.
// 0x000000014046F700
int SKILLS_SrvDo068_BasicShout(Game*g,Unit*u,int skill,int level){if(u)u->flags|=0x40;if(!GetSkill(g->version,skill))return 0;int missile=Progressive(u,skill);if(missile<0||missile>=MissileCount(g->version))return 0;Ring(g,u,u,missile,skill,level,Context(u),0);Warcry(g,u,u,skill,level);return 1;}
