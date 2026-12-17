#include "D2Assert.h"
// Non-original minimal item/skill descriptor table prefixes; existing public type-check ABI retained.
struct ItemData{char p[0x4e];unsigned short index;};struct Unit{int type;char p4[0xc];ItemData* data;char p18[0x1a5];unsigned char version;};struct Entry{int a,b,skill22,skill18;char p[0x10];};struct Tables{char p[0x1690];Entry* entries;unsigned long long count;};struct D2DataTablesSlotStrc{Tables* pDataTables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
int sub_0000000140273980(void*,int); // 0x0000000140273980
inline unsigned short Index(Unit* unit){if(unit->type==4&&unit->data)return unit->data->index;return 0;}
// 0x0000000140317F20
int sub_0000000140317F20(Unit* unit){D2_ASSERT(unit);if(!sub_0000000140273980(unit,22)&&!sub_0000000140273980(unit,18))return -1;auto index=Index(unit);auto version=unit->version;D2_ASSERT(version>=1&&version<=3);auto tables=g_aDataTables[version].pDataTables;if(index>=tables->count)return -1;auto entry=&tables->entries[index];if(!entry)return -1;if(sub_0000000140273980(unit,22))return entry->skill22;if(sub_0000000140273980(unit,18))return entry->skill18;return -1;}
