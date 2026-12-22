#include "D2Assert.h"
struct D2DataTables
{
    char pad[0x1160];
    unsigned long long nMissilesTxtRecordCount;                  // +0x1160
};
struct D2DataTablesSlotStrc
{
    D2DataTables* pDataTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

// 93847: 0x00000001401B89A0 (no function here; every other marker is this build's)
int DATATBLS_GetMissilesTxtCount(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return static_cast<int>(g_aDataTables[nVersion].pDataTables->nMissilesTxtRecordCount);
}
