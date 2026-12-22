#include <cstdint>

#include "D2Assert.h"
struct D2UnitStrc {char pad[0x1bd];unsigned char tableIndex;};
uint32_t sub_000000014029D380(D2UnitStrc* pUnit, int nIndex);   // 0x000000014029D380
struct StateRecord {char pad[0x40];int value;};
struct Tables {char pad[0x2c8];StateRecord* records;unsigned long long count;char pad2d8[0x228];short* selected;unsigned long long selectedCount;};
struct D2DataTablesSlotStrc {Tables* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs typed state records/count and selected-id-list view at2C8/2D0/500/508.
inline Tables* UnitTables(D2UnitStrc* unit){D2_ASSERT(unit && unit->tableIndex>=1 && unit->tableIndex<=3);return g_aDataTables[unit->tableIndex].pDataTables;}
inline StateRecord* Record(unsigned char version,short id){D2_ASSERT(version>=1 && version<=3);StateRecord* result=nullptr;if(id>=0){auto table=g_aDataTables[version].pDataTables;if(static_cast<unsigned long long>(id)<table->count)result=&table->records[id];}return result;}
// 0x000000014029D970
int sub_000000014029D970(D2UnitStrc* unit) {
 int result=0;auto table=UnitTables(unit);
 for(auto p=table->selected,end=p+table->selectedCount;p!=end;++p) {
  auto id=*p;
  if(sub_000000014029D380(unit, id)){result=Record(unit->tableIndex,id)->value;break;}
 }
 return result;
}
