#include "D2Assert.h"

struct sub_00000001402C14E0_Entry { char* pData; void* pExtra; };
extern sub_00000001402C14E0_Entry g_aDataTables[];   // 0x0000000141E14C40
// iblis: differs this unit's own view of the types; same registers and sizes
int sub_00000001402C13B0(unsigned char nType, const char* szText, int* pValue, int nArg4, int nArg5, int nArg6, void* pTable);   // 0x00000001402C13B0
void sub_00000001402C0CA0(unsigned char nType, void* pA, void* pB, void* pC, int nUnused5, int nUnused6, int nUnused7, int (*pfnCallback)(unsigned char, const char*, int*, int, int, int, void*), void* pTable);   // 0x00000001402C0CA0

// 0x00000001402C14E0
void sub_00000001402C14E0(unsigned char nType, void* pA, void* pB, void* pC)
{
    D2_ASSERT(nType >= 1 && nType <= 3);
    sub_00000001402C0CA0(nType, pA, pB, pC, 1, 2, 3, sub_00000001402C13B0, g_aDataTables[nType].pData + 0x138);
}
