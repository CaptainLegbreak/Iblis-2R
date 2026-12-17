#include "D2Assert.h"
struct Record_14026DAD0 {char pad[0xe3];unsigned char color;char tail[4];};
Record_14026DAD0* sub_000000014026DAD0(unsigned char,int); // 0x000000014026DAD0
struct ItemRecord {char pad[0x12e];short type;char gap[0x1bc-0x130];unsigned char color;};
struct ColorTables {char pad[0x1328];int count;};
struct D2DataTablesSlotStrc {ColorTables* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_0000000141E14C40[4]; // 0x0000000141E14C40
// iblis: differs typed color-count view at1328.
// 0x000000014026E610
unsigned char sub_000000014026E610(unsigned char version,ItemRecord* item){unsigned char result=0;if(!item)return result;D2_ASSERT(version>=1&&version<=3);auto slot=&g_0000000141E14C40[version];auto color=item->color;if(color<slot->pDataTables->count&&color!=46)return color;auto type=sub_000000014026DAD0(version,item->type);if(type){auto fallback=type->color;if(fallback<slot->pDataTables->count)result=fallback;}return result;}
