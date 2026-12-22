#include "D2Assert.h"
struct D2DataTables
{
    char pad[0x1268];
    unsigned long long nOverlayTxtRecordCount;                  // +0x1268
};
struct D2DataTablesSlotStrc
{
    D2DataTables* pDataTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

// 93847: 0x0000000140214160 (no function here; every other marker is this build's)
int DATATBLS_GetOverlayTxtCount(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return static_cast<int>(g_aDataTables[nVersion].pDataTables->nOverlayTxtRecordCount);
}
