#include "D2Assert.h"
struct D2UnitStrc{char pad[0x1bd];unsigned char version;};struct Record_1401B75D0{char pad[0x1e];unsigned short group;};struct Tables{char pad[0x2d0];int count;};struct Slot{Tables*table;void*other;};extern Slot g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs Observed low-DWORD count view of the version table at2D0; shared declarations use other table prefix views.
Record_1401B75D0* sub_00000001401B75D0(unsigned char,int); // 0x00000001401B75D0
unsigned sub_000000014029D380(D2UnitStrc*,int); // 0x000000014029D380
// iblis: differs Exact submitted29D380 returns uint32_t; older int declarations consume only its truth value, as does this caller.
// 0x000000014048B2F0
int sub_000000014048B2F0(D2UnitStrc*unit,int id){unsigned char version;if(!unit)version=0;else version=unit->version;auto record=sub_00000001401B75D0(version,id);if(!record)return 0;unsigned short group=record->group;if(!group)return 0;int found=0;D2_ASSERT(version>=1&&version<=3);int count=g_aDataTables[version].table->count;for(int i=0;i<count;++i)if(i!=id&&sub_00000001401B75D0(version,i)->group==group)if(sub_000000014029D380(unit,i))found=1;return found;}
