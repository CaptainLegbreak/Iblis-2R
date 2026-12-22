#include "D2Assert.h"
struct D2DataTables
{
    char pad[0x2D0];
    unsigned long long nStatesTxtRecordCount;                  // +0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTables* pDataTables;              // 0x00
    void* pUnused;                          // 0x08
};
struct D2StatListExStrc
{
    char pad00[0x1C];
    int dwFlags1C;                          // 0x1C
    char pad20[0xB10];
    unsigned int aStateBits[8];             // 0xB30
};
struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x00
    char pad04[0x84];
    D2StatListExStrc* pStatListEx;          // 0x88
    char pad90[0x1BD - 0x90];
    unsigned char nDataSet;                 // 0x1BD
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

// 93847: 0x00000001403351B0 (no function here; every other marker is this build's)
int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (pUnit)
    {
        switch (pUnit->dwUnitType)
        {
        case 0:
        case 1:
        case 3:
            unsigned char nVersion = pUnit->nDataSet;
            D2_ASSERT(nVersion >= 1 && nVersion <= 3);
            if (nState >= 0 && nState < static_cast<int>(g_aDataTables[nVersion].pDataTables->nStatesTxtRecordCount))
            {
                D2StatListExStrc* pStatListEx = pUnit->pStatListEx;
                if (pStatListEx && pStatListEx->dwFlags1C < 0)
                    return (pStatListEx->aStateBits[nState / 32] & (1u << (nState % 32))) != 0;
            }
            break;
        }
    }
    return 0;
}
