#include "D2Assert.h"
struct Unit{int type,id;unsigned guid;int mode;char pad10[0x1ad];unsigned char version;};struct Record_1400670E0{char pad[0x32];short base;};struct Tables{char pad[0xF60];int count;};struct Slot{Tables*table;void*other;};extern Slot g_aDataTables[]; // 0x0000000141D259C0
// iblis: differs Version-table prefix view exposes the full-width count atF98 used by this routine.
Record_1400670E0* sub_00000001400670E0(unsigned char,int); // 0x00000001400670E0
// 0x00000001404501E0
int sub_00000001404501E0(unsigned char version,Unit*unit){if(!unit||unit->type!=1)return 0;int mode=unit->mode;if(!mode||mode==12)return 0;int id=unit->id;auto record=sub_00000001400670E0(unit->version,id);if(record)id=record->base;if(id<0)return 0;D2_ASSERT(version>=1&&version<=3);if(id>=g_aDataTables[version].table->count)return 0;
// Observed predicate compares the low16-bit identifier after its full32-bit range guard.
if(static_cast<short>(id)==118)return 1;return 0;}
