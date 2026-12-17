#include "D2Assert.h"
struct Record {char data[0x120];};
struct Tables {char pad[0x1578];Record* records;};
struct D2DataTablesSlotStrc {Tables* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs typed table view exposes the proved record pointer at1578.
// 0x00000001402E1A40
void sub_00000001402E1A40(unsigned char version,int id,void* unused,Record* output) {
 D2_ASSERT(version>=1 && version<=3);
 *output=g_aDataTables[version].pDataTables->records[id];
}
