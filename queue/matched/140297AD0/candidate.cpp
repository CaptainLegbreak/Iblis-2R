#include "D2Assert.h"
struct Record {char data[0x120];};
struct Tables {char pad[0x1558];Record* records;};
struct D2DataTablesSlotStrc {Tables* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
// 0x0000000140297AD0
void sub_0000000140297AD0(unsigned char version,int id,void* unused,Record* output) {
 D2_ASSERT(version>=1 && version<=3);
 *output=g_aDataTables[version].pDataTables->records[id];
}
