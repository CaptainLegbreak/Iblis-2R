// arguments 5 and 6 and 7 of sub_00000001402C0CA0 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
#include "D2Assert.h"
struct D2DataTablesSlotStrc
{
    char* pDataTables;
    void* pUnused08;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
bool sub_00000001402C0CA0(unsigned char nVersion, void* p2, void* p3, int n4, int n5, int n6, int n7, void* pfnRead, void* pTable);   // 0x00000001402C0CA0
int sub_00000001402C1F00(unsigned char nType, const char* szText, int* pValue, int nArg4, int nArg5, int nArg6, void* pTable);   // 0x00000001402C1F00

// Loads one data table for data version 1 to 3 (args 5 to 7 are unused; LTCG dropped their stores in the original).
// 0x00000001402C2040
bool sub_00000001402C2040(unsigned char nVersion, void* p2, void* p3, int n4)
{
    D2_ASSERT((unsigned char)(nVersion - 1) <= 2);
    return sub_00000001402C0CA0(nVersion, p2, p3, n4, 0, 0, 0, (void*)sub_00000001402C1F00, g_aDataTables[nVersion].pDataTables + 0x1C0);
}
