// arguments 5 and 6 and 7 of sub_00000001402C0CA0 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
#include "D2Assert.h"

struct D2DataTablesSlotStrc { char* pData; void* pExtra; };
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
int sub_00000001402C13B0(unsigned char nType, const char* szText, int* pValue, int nArg4, int nArg5, int nArg6, void* pTable);   // 0x00000001402C13B0
void sub_00000001402C0CA0(unsigned char nType, void* pA, void* pB, void* pC, int nUnused5, int nUnused6, int nUnused7, int (*pfnCallback)(unsigned char, const char*, int*, int, int, int, void*), void* pTable);   // 0x00000001402C0CA0

// 0x00000001402C1540
void sub_00000001402C1540(unsigned char nType, void* pA, void* pB, void* pC)
{
    D2_ASSERT(nType >= 1 && nType <= 3);
    sub_00000001402C0CA0(nType, pA, pB, pC, 0, 0, 0, sub_00000001402C13B0, g_aDataTables[nType].pData + 0x150);
}
