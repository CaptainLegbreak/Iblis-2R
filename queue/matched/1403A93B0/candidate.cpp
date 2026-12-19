#include "D2Assert.h"
// Variable-sized engine allocation exposes its state bitset after the verified prefix.
struct StatList{char pad[0x1c];int flags;char pad20[0xb10];unsigned stateBits[0];};
struct D2UnitStrc{char pad[0x88];StatList*stats;char pad90[0x98];unsigned flags2;char pad12C[0x91];unsigned char version;};
// non-original: low-DWORD view of the state-table count, matching this caller's signed32 reads.
struct D2DataTablesStrc{char pad[0x2d0];int stateCount;};struct D2DataTablesSlotStrc{D2DataTablesStrc*pDataTables;void*pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
struct Record_1401B75D0{char pad[0x12];unsigned char flags;};
Record_1401B75D0* sub_00000001401B75D0(unsigned char,int); // 0x00000001401B75D0
void sub_00000001402AA2B0(D2UnitStrc*); // 0x00000001402AA2B0
__forceinline D2DataTablesStrc* Tables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].pDataTables;}
// 0x00000001403A93B0
void sub_00000001403A93B0(D2UnitStrc*unit){D2_ASSERT(unit&&unit->version>=1&&unit->version<=3);auto table=g_aDataTables[unit->version].pDataTables;if(table->stateCount<=189)return;auto list=unit->stats;if(list&&list->flags<0){unsigned old=list->stateBits[5];list->stateBits[5]=old|0x20000000;if(!(old&0x20000000)){auto version=unit->version;int words=(Tables(version)->stateCount+31)/32;list->stateBits[5+words]|=0x20000000;auto record=sub_00000001401B75D0(version,189);if(record&&record->flags&2)unit->flags2|=8;}}sub_00000001402AA2B0(unit);}
