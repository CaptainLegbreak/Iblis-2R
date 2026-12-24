// arguments 5 and 6 and 7 of sub_000000014028C8D0 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
#include "D2Assert.h"

struct D2DataTablesSlotStrc { char* pData; void* pExtra; };
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
void sub_000000014028D8C0();   // 0x000000014028D8C0
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_000000014028C8D0(unsigned char nType, void* pA, void* pB, void* pC, int nUnused5, int nUnused6, int nUnused7, int (*pfnCallback)(unsigned char, const char*, int*, int, int, int, void*), void* pTable);   // 0x000000014028C8D0

// 0x000000014028D920
void sub_000000014028D920(unsigned char nType, void* pA, void* pB, void* pC)
{
    D2_ASSERT(nType >= 1 && nType <= 3);
    sub_000000014028C8D0(nType, pA, pB, pC, 0, 0, 0, reinterpret_cast<int(*)(unsigned char,char const*,int*,int,int,int,void*)>(sub_000000014028D8C0), g_aDataTables[nType].pData + 0x228);
}
