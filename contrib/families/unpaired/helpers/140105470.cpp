#include "D2Assert.h"
struct D2DataTables
{
    char pad[0xF98];
    unsigned long long nMonStatsTxtRecordCount;                  // +0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTables* pDataTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

// 93847: 0x0000000140105470 (no function here; every other marker is this build's)
short MONSTERS_CheckMonsterId(unsigned char nVersion, int nMonsterId)
{
    if (nMonsterId < 0)
        return -1;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nMonsterId >= static_cast<int>(g_aDataTables[nVersion].pDataTables->nMonStatsTxtRecordCount))
        return -1;
    return static_cast<short>(nMonsterId);
}
