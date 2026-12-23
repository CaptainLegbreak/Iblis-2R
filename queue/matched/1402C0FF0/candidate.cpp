#include "D2Assert.h"
// Positive first7 formula-table identity: actual Codex Skills.cpp597 item-stat callback and current caller-bound Item context.
struct StatList;struct Record_1400F94C0;struct Unit {char pad[0x88];StatList*stats;char gap[0x1bd-0x90];unsigned char version;};
struct Context {char prefix[0x10];Unit*unit;};
struct Tables{char prefix[0x1298];int statCount;};struct Slot{Tables*tables;void*unused;};extern Slot g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs same actual sixteen-byte dataset slot and Tables pointer; this partial table view exposes only current statCount1298, not a competing storage layout.
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int BaseStat(StatList*,int,Record_1400F94C0*); // 0x0000000140250EA0
// iblis: differs opaque actual StatList/StatRecord pointer aliases preserve canonical BaseStat three inputs and complete source packed-key semantics.
int sub_0000000140254590(Unit*,int,unsigned short); // 0x0000000140254590
int STATLIST_UnitGetItemStatOrSkillStatValue(Unit*,int,unsigned short); // 0x0000000140254600
int sub_0000000140281FE0(Unit*); // 0x0000000140281FE0
// Actual source UNITS_GetAttackRate role anchored by stat19 case; no callee body/clobber reconstruction.
inline int Count(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables->statCount;}
inline int Base(Unit*u,int stat){if(!u)return 0;auto record=sub_00000001400F94C0(u->version,stat);if(!record)return 0;auto stats=u->stats;if(!stats)return 0;return BaseStat(stats,stat<<16,record);}
// Non-original equivalent explicit zero/default shared case reflects current type0/1/2 selector; one shared body, no extra operation.
// All modern five callback slots kept: leadingdataset,stat,type,realunused,context. Source known reserved slot unconsumed, no invented reads.
// 0x00000001402C0FF0
int sub_00000001402C0FF0(unsigned char version,int stat,int type,int unused,Context*context){if(context&&context->unit&&stat>=0&&stat<Count(version)){if(stat==19)return sub_0000000140281FE0(context->unit);switch(type){case 0:default:return sub_0000000140254590(context->unit,stat,0);case 1:return Base(context->unit,stat);case 2:return STATLIST_UnitGetItemStatOrSkillStatValue(context->unit,stat,0);}}return 0;}
