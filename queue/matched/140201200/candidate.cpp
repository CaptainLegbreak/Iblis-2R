#include <cstdint>

#include "D2Assert.h"
struct D2UnitStrc { char unknown[0x1BD]; unsigned char tableIndex; };
struct D2DataTablesStrc { char unknown[0x2D0]; int nFlagCount; };
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90
uint32_t sub_000000014029D380(D2UnitStrc* pUnit, int nIndex);   // 0x000000014029D380
// non-original: partial record view inferred from observed signed field access.
struct RecordView_140201200 { char unknown[0xA0]; short flag; };
// 0x0000000140201200
int sub_0000000140201200(D2UnitStrc* unit,int id) {
 unsigned char version;
 if(!unit) version=0; else version=unit->tableIndex;
 auto record=(RecordView_140201200*)((void*)sub_000000014006CD90(version, id));
 if(record && record->flag>=0) {
  short flag=record->flag;
  D2_ASSERT(version>=1 && version<=3);
  if(flag<g_aDataTables[version].pDataTables->nFlagCount && !sub_000000014029D380(unit, flag)) return 1;
 }
 return 0;
}


