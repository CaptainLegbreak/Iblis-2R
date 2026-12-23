#include "D2Assert.h"
#include <cstdint>
struct Unit{int type;};
struct StatList;
StatList* sub_00000001402CD720(Unit*,Unit*,int,int); // 0x1402CD720
void sub_0000000140254130(unsigned char,StatList*,int,int,unsigned short); // 0x140254130
struct Tables{char pad[0x1290];char* records;unsigned long long count;};
struct D2DataTablesSlotStrc{Tables* tables;void* other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141E14C40
// iblis: differs Observed stat-record table prefix1290/1298.
// 0x1402D3080
int sub_00000001402D3080(unsigned char version,void*,Unit* owner,Unit* item,void* required,void*,void*,void*,void*,int state,int flags){if(!item||item->type!=4||!required)return 0;D2_ASSERT(version);D2_ASSERT(version>=1&&version<=3);auto tables=g_aDataTables[version].tables;if(tables->count<=152)return 0;
// non-original: integer record-address view preserves observed adjusted-address null guard without null-member arithmetic.
auto record=reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(tables->records)+0xc060);if(!record)return 0;auto stats=sub_00000001402CD720(owner,item,state,flags);if(!stats)return 0;sub_0000000140254130(version,stats,152,1,0);return 1;}
