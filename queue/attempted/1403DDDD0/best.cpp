#include "D2Assert.h"
// Non-original minimal state-word layout; signedDWORD count access follows this exact callsite while existing table getter reads64bits.
struct StatList{char p[0x1c];int flags;char p20[0xb2c];unsigned words[1];};struct Unit{char p[0x88];StatList* stats;char p90[0x98];unsigned flagsEx;char p12c[0x91];unsigned char version;};struct Tables{char p[0x2d0];int count;};struct D2DataTablesSlotStrc{Tables* pDataTables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
struct Record_1401B75D0{char p[0x12];unsigned char flags;char tail[0x31];};
Record_1401B75D0* sub_00000001401B75D0(unsigned char,int); // 0x00000001401B75D0
void sub_00000001402AA2B0(Unit*); // 0x00000001402AA2B0
// iblis: differs same Unit prefix as canonical D2UnitStrc.
void sub_00000001403DDD40(Unit*,int); // 0x00000001403DDD40
// 0x00000001403DDDD0
void sub_00000001403DDDD0(Unit* unit,int mode){D2_ASSERT(unit&&unit->version>=1&&unit->version<=3);auto version=unit->version;if(g_aDataTables[version].pDataTables->count>228){auto stats=unit->stats;if(stats&&stats->flags<0){auto old=stats->words[0];stats->words[0]=old|0x10;if(!(old&0x10)){version=unit->version;D2_ASSERT(version>=1&&version<=3);int count=g_aDataTables[version].pDataTables->count;int offset=(count+31)/32;stats->words[offset]|=0x10;auto record=sub_00000001401B75D0(version,228);if(record&&(record->flags&2))unit->flagsEx|=8;}}sub_00000001402AA2B0(unit);}sub_00000001403DDD40(unit,mode);}
