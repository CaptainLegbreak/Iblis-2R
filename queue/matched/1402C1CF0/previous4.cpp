#include "D2Assert.h"

struct D2DataTablesSlotStrc { char* pData; void* pExtra; };
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
void sub_00000001402C1C90();   // 0x00000001402C1C90
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001402C0CA0(unsigned char nType, void* pA, void* pB, void* pC, int nUnused5, int nUnused6, int nUnused7, int (*pfnCallback)(unsigned char, const char*, int*, int, int, int, void*), void* pTable);   // 0x00000001402C0CA0

// 0x00000001402C1CF0
void sub_00000001402C1CF0(unsigned char nType, void* pA, void* pB, void* pC)
{
    D2_ASSERT(nType >= 1 && nType <= 3);
    sub_00000001402C0CA0(nType, pA, pB, pC, 1, 2, 3, reinterpret_cast<int(*)(unsigned char,char const*,int*,int,int,int,void*)>(sub_00000001402C1C90), g_aDataTables[nType].pData + 0x260);
}
