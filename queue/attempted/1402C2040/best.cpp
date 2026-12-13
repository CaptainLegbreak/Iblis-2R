#include "D2Assert.h"
struct D2DataTablesSlotStrc
{
    char* pTables;
    void* pUnused08;
};
extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40
bool sub_00000001402C0CA0(unsigned char nVersion, void* p2, void* p3, int n4, void* p5, void* p6, void* p7, void* pfnRead, void* pTable);   // 0x00000001402C0CA0
void sub_00000001402C1F00();   // 0x00000001402C1F00

// Loads one data table for data version 1 to 3 (args 5 to 7 are unused; LTCG dropped their stores in the original).
// 0x00000001402C2040
bool sub_00000001402C2040(unsigned char nVersion, void* p2, void* p3, int n4)
{
    D2_ASSERT((unsigned char)(nVersion - 1) <= 2);
    return sub_00000001402C0CA0(nVersion, p2, p3, n4, 0, 0, 0, (void*)sub_00000001402C1F00, g_0000000141E14C40[nVersion].pTables + 0x1C0);
}
