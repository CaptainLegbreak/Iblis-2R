#include "D2Assert.h"
struct Record{char pad[0x2c];int id;char pad30[0x2c];unsigned char type;char pad5d[3];};
struct D2DataTablesStrc{char pad[0x18c8];Record*records;unsigned long long count;};
struct D2DataTablesSlotStrc{D2DataTablesStrc*pDataTables;void*pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
// 0x0000000140259D10
Record* sub_0000000140259D10(unsigned char version,int id,unsigned char type){D2_ASSERT(version>=1&&version<=3);auto table=g_aDataTables[version].pDataTables;D2_ASSERT(table->count);auto current=table->records;auto end=current+table->count;for(;current!=end;++current)if(current->id==id&&(type==0x62||current->type==0x62||current->type==type))break;D2_ASSERT(current!=table->records+table->count);return current;}
