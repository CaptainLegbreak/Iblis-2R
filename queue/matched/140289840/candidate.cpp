#include "D2Assert.h"
#include <cstdint>
struct Unit{int type;};
struct StatList;
StatList* sub_0000000140283DB0(Unit*,Unit*,int,int); // 0x140283DB0
void STATLIST_AddStat(unsigned char,StatList*,int,int,unsigned short); // 0x14020E2F0
struct Tables{char pad[0x1258];char* records;unsigned long long count;};
struct D2DataTablesSlotStrc{Tables* tables;void* other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141D259C0
// 0x140289840
int sub_0000000140289840(unsigned char version,void*,Unit* owner,Unit* item,void* required,void*,void*,void*,void*,int state,int flags){if(!item||item->type!=4||!required)return 0;D2_ASSERT(version);D2_ASSERT(version>=1&&version<=3);auto tables=g_aDataTables[version].tables;if(tables->count<=152)return 0;
// non-original: integer record-address view preserves observed adjusted-address null guard without null-member arithmetic.
auto record=reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(tables->records)+0xc060);if(!record)return 0;auto stats=sub_0000000140283DB0(owner,item,state,flags);if(!stats)return 0;STATLIST_AddStat(version,stats,152,1,0);return 1;}
