#include "D2Assert.h"
struct Record{unsigned short id;short level;char pad4[0x4c];};
struct Tables{char pad[0xdb0];Record*records;unsigned long long count;};struct D2DataTablesSlotStrc{Tables*pDataTables;void*pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs verified table prefix for the80B indexed range.
// 0x00000001402B3D00
Record* sub_00000001402B3D00(unsigned char version,unsigned short index,int level){D2_ASSERT(version>=1&&version<=3);if(!index)return nullptr;auto table=g_aDataTables[version].pDataTables;if(index>=table->count)return nullptr;auto record=&table->records[index];if(level>0&&record->id){auto next=record+1;while(next->id==record->id){if(next->level>level)break;record=next;++next;}}return record;}
