#include "D2Assert.h"
struct D2GameStrc;struct D2UnitStrc;
struct Chain37C010{char p0[0x60];D2GameStrc* game;int id,type;char p70[0x20];unsigned count;};
struct Monster37C010{char p0[0x38];Chain37C010* chain;};
struct D2UnitStrc{int type,classId,id;char pC[4];Monster37C010* monster;char p18[0x1A5];unsigned char version;};
D2UnitStrc* sub_00000001403772D0(D2GameStrc*,int,int); // 0x00000001403772D0
int sub_0000000140363C70(D2UnitStrc*,int); // 0x0000000140363C70
struct Record37C010{int id;unsigned char flag;char p5[0xC3];};
struct D2DataTablesStrc{char p0[0x12F8];Record37C010* records;unsigned long long count;};struct D2DataTablesSlotStrc{D2DataTablesStrc* pDataTables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
inline Record37C010* Lookup(unsigned char version,int id){D2_ASSERT(version>=1&&version<=3);if(id>=0){auto table=g_aDataTables[version].pDataTables;if((unsigned long long)id<table->count)return &table->records[id];}return nullptr;}
// Non-original live unit/owner-chain/table views; iterative owner traversal preserves each observed flag reset.
// 0x000000014037C010
bool sub_000000014037C010(D2UnitStrc* unit,D2UnitStrc* previous,unsigned char* flag){*flag=0;while(unit){switch(unit->type){case 0:{int id=sub_0000000140363C70(unit,!previous ? 0xFFFFFFFF : previous->id);auto record=Lookup(previous?previous->version:0,id);if(record)*flag=record->flag&1;return true;}case 1:{auto monster=unit->monster;if(monster&&monster->chain&&monster->chain->count>0){auto chain=monster->chain;if(!chain->game){*flag=0;return false;}auto next=sub_00000001403772D0(chain->game,chain->type,chain->id);*flag=0;previous=unit;unit=next;break;}return false;}default:return false;}}return false;}


