#include <cstdint>

#include "D2Assert.h"
struct D2UnitStrc { char unknown[0x1BD]; unsigned char tableIndex; };
struct D2DataTablesStrc { char unknown[0x298]; int nFlagCount; };
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390
uint32_t sub_0000000140255660(D2UnitStrc* pUnit, int nIndex);   // 0x0000000140255660
// non-original: partial record view inferred from observed signed field access.
struct RecordView_1401B4BA0 { char unknown[0xA0]; short flag; };
// 0x00000001401B4BA0
int sub_00000001401B4BA0(D2UnitStrc* unit,int id) {
 unsigned char version;
 if(!unit) version=0; else version=unit->tableIndex;
 auto record=(RecordView_1401B4BA0*)((void*)sub_0000000140067390(version, id));
 if(record && record->flag>=0) {
  short flag=record->flag;
  D2_ASSERT(version>=1 && version<=3);
  if(flag<g_aDataTables[version].pDataTables->nFlagCount && !sub_0000000140255660(unit, flag)) return 1;
 }
 return 0;
}
