#include "D2Assert.h"
// Non-original observed unit/table/state-list prefixes.
struct Unit_140254A60{char pad[0x1bd];unsigned char version;};struct D2UnitStrc;struct Entry_140254A60{char pad[0x1c];int flags;};struct sub_00000001402533C0_Data;
struct D2DataTablesStrc{char pad[0x488];short* states;unsigned long long count;};struct D2DataTablesSlotStrc{D2DataTablesStrc* pDataTables;void* unused;};
extern D2DataTablesSlotStrc g_0000000141E14C40[4]; // 0x0000000141E14C40
unsigned sub_000000014029D380(D2UnitStrc*,int); // 0x000000014029D380
Entry_140254A60* sub_0000000140254A60(Unit_140254A60*,int); // 0x0000000140254A60
void sub_0000000140252850(unsigned char,void*); // 0x0000000140252850
void sub_0000000140253270(unsigned char,sub_00000001402533C0_Data*); // 0x0000000140253270
// 0x00000001403C3040
int sub_00000001403C3040(Unit_140254A60* unit){unsigned char changed=0;D2_ASSERT(unit&&unit->version>=1&&unit->version<=3);auto table=g_0000000141E14C40[unit->version].pDataTables;auto end=table->states+table->count;for(auto state=table->states;state!=end;++state){int id=*state;if(sub_000000014029D380((D2UnitStrc*)unit,id)){auto list=sub_0000000140254A60(unit,id);if(list){sub_0000000140252850(unit->version,list);if(list->flags>=0)sub_0000000140253270(unit->version,(sub_00000001402533C0_Data*)list);changed=1;}}}return changed;}
