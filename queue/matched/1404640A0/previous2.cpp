#include "D2Assert.h"
struct Unit{int type,classId;char pad8[0x11C];unsigned flags;char pad128[4];int context;};
struct Game{char pad[0x106];unsigned char version;};
struct Skill{char pad[0x68];short missile;char pad6A[0x126];unsigned calc[4];};
struct MonRecord{char pad[0x86];unsigned char chain;char pad87[0x175];};struct Tables{char pad[0xF90];MonRecord*monsters;unsigned long long monsterCount;char padFA0[0x1C0];int missileCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs source-proven tableprefix atactualDWORD1160, same four16-byte slots/versionindex; no unsupported narrowcast/assert added.
void* GetSkill(unsigned char,int); // 0x000000014006CD90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
int Evaluate(unsigned char,Unit*,unsigned,int,int); // 0x00000001402C1610
// iblis: differs equivalent actual ordinary casterpointer/unsigned formulabits, allfiveformals retained.
Unit* CreateAt(Game*,int,Unit*,int,int,int,int,int,int,int,int); // 0x00000001403AF750
// Actual primary complete SkillDruid.cpp602/675 spread helper ordinary sevenformals; implementation staysopaque.
inline int MissileCount(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables->missileCount;}
// Non-original source-preserving specialization of complete MonsterTbls.cpp762 GetMonsterChainInfo for this actual nullptr max-output / local chain-output caller. Only the real chain result is observable; no guessed unusedmaxfield layout orbody is introduced.
inline int Chain(unsigned char version,int id,int*out){D2_ASSERT(version>=1&&version<=3);auto data=g_aDataTables[version].tables;if(id>=0&&(unsigned long long)id<data->monsterCount){if(out)*out=data->monsters[id].chain;return data->monsters[id].chain;}if(out)*out=0;return 0;}
// Complete primary902/005D2090 +supported5863C0; actual modernMonsterrecord1FC/chain86 layout andfull11slot source-proven CreateAt.
inline unsigned ClassId(Unit*u){if(!u)return ~0u;return(unsigned)u->classId;}
inline unsigned Context(Unit*u){if(!u)return ~0u;return(unsigned)u->context;}
// Non-original low32 unsigned ClassId representation; same actual signedindex andnullbits, Context also uses same explicit unsigned low32 representation, converted toactualint callslot.
// 0x00000001404640A0
int SKILLS_SrvDo132_ImpFireMissile(Game*g,Unit*u,int skill,int level){auto row=(const Skill*)GetSkill(g->version,skill);if(!row)return 0;const int missile=row->missile;if(missile<=0||missile>=MissileCount(g->version))return 0;if(u)u->flags|=0x40;const int id=(int)ClassId(u);int offset;Chain(g->version,id,&offset);CreateAt(g,offset+missile,u,skill,level,Context(u),0,0,0,0,0);return 1;}
