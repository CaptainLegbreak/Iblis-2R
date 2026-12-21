#include "D2Assert.h"
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
extern int g_dwBitMasks[];   // 0x000000014165ABB0
struct Table_140392D30
{
    char aUnk0000[0x1430];
    unsigned long long nCount;              // 0x1430
    char aUnk1438[0x8];
    unsigned int* pBits;                    // 0x1440
    char aUnk1448[0x10];
    int nStride;                            // 0x1458
};

// 0x0000000140392D30
unsigned int sub_0000000140392D30(unsigned char nVersion, int nFirst, int nSecond)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nFirst > 0)
    {
        Table_140392D30* pTable = (Table_140392D30*)g_aDataTables[nVersion].pDataTables;
        if ((unsigned long long)nFirst < pTable->nCount && nSecond > 0 && (unsigned long long)nSecond < pTable->nCount)
            return pTable->pBits[(long long)(nSecond * pTable->nStride) + ((long long)nFirst >> 5)] & g_dwBitMasks[nFirst & 0x1F];
    }
    return 0;
}
