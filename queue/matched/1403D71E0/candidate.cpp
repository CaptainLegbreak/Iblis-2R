#include "D2Assert.h"
struct StatList{char pad[0x1c];int ownership;char pad2[0xb1c];// non-original: variable trailing state-word view; extent is supplied by the native table count, not a claimed one-element array.
unsigned* states(){return reinterpret_cast<unsigned*>(reinterpret_cast<char*>(this)+0xb3c);}};
struct D2UnitStrc{int type;char pad[8];int mode;char pad2[0x78];StatList* stats;char pad3[0x48];void* extra;char pad4[0x48];unsigned flags;char pad5[0x91];unsigned char version;};
struct D2DataTablesStrc{char pad[0x2d0];int count;};struct D2DataTablesSlotStrc{D2DataTablesStrc* tables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141E14C40
struct Record_1401B75D0{char pad[0x12];unsigned char flags;};
Record_1401B75D0* sub_00000001401B75D0(unsigned char,int); // 0x1401B75D0
void sub_00000001402AA2B0(D2UnitStrc*); // 0x1402AA2B0
__forceinline D2DataTablesStrc* Tables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables;}
// 0x1403D71E0
void sub_00000001403D71E0(D2UnitStrc* unit){if(!unit||unit->type!=1||!unit->extra)return;if(Tables(unit->version)->count>187){auto stats=unit->stats;if(stats&&stats->ownership<0){unsigned previous=stats->states()[2];stats->states()[2]=previous|134217728;if(!(previous&134217728)){unsigned char currentVersion=unit->version;int count=Tables(currentVersion)->count;stats->states()[2+(count+31)/32]|=134217728;auto record=sub_00000001401B75D0(currentVersion,187);if(record&&(record->flags&2))unit->flags|=8;}}sub_00000001402AA2B0(unit);}}
