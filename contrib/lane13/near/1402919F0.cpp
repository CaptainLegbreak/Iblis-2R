// iblis: std:c++17
// Non-original DWORD count accessor view preserves this call site signed low-word bound; existing tablegetter uses full64-bit count.
#include "D2Assert.h"
// Non-original minimal state/stat table fields share the actual version slot, and retain its reload after external calls.
struct D2UnitStrc{char p[0x1bd];unsigned char version;};struct Record_1401B7560{char p[0x74];short stat;char p76[0x2a];short state;char tail[0x24a];};struct Record_1400DD5D0{char p[0x144];};struct StatRecord;struct StatList;
struct D2DataTablesStrc{char p[0x2d0];int stateCount;char p2d4[0xfc4];union{unsigned long long statCount;struct{int statCountLow;unsigned statCountHigh;};};};struct D2DataTablesSlotStrc{D2DataTablesStrc* pDataTables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
Record_1401B7560* sub_0000000140067390(unsigned char,int); // 0x0000000140067390
unsigned sub_0000000140255660(D2UnitStrc*,int); // 0x0000000140255660
// iblis: differs actual submitted definition returns uint32, prior declaration-only registry int.
StatList* sub_000000014020EC20(D2UnitStrc*,int); // 0x000000014020EC20
// iblis: differs actual Entry_14020EC20 is the existing stat-list object, same pointer ABI.
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int sub_000000014020BB00(StatList*,int,StatRecord*); // 0x000000014020BB00
// 0x000000014024A9A0
int sub_000000014024A9A0(D2UnitStrc* unit,int skill){unsigned char version;if(!unit)version=0;else version=unit->version;auto record=sub_0000000140067390(version,skill);if(!record)return 0;if(record->state<0)return 0;D2_ASSERT(version>=1&&version<=3);auto& slot=g_aDataTables[version];if(record->state>=slot.pDataTables->stateCount)return 0;if(!sub_0000000140255660(unit,record->state))return 0;auto list=sub_000000014020EC20(unit,record->state);if(!list)return 0;short stat=record->stat;if(stat<0||stat>=(g_aDataTables[version]).pDataTables->statCountLow)return 0;auto statRecord=sub_00000001400DD5D0(version,stat);if(!statRecord)return 0;return sub_000000014020BB00(list,stat<<16,(StatRecord*)statRecord);}


