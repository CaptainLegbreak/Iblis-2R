#include "D2Assert.h"
struct D2DataTables { unsigned char pad0[0xF60]; unsigned long long nMonStats; };
D2DataTables* DATATBLS_GetDataTables(unsigned char); // 0x0000000140300A90
// 0x00000001400F84F0
int DATATBLS_GetMonStatsCount(unsigned char nDataSet)
{
    const auto nCount = DATATBLS_GetDataTables(nDataSet)->nMonStats;
    const int nNarrowed = static_cast<int>(nCount);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nNarrowed) == nCount && nNarrowed >= 0);
    return nNarrowed;
}
