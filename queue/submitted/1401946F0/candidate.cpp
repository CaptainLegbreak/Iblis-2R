// Applies the light of a unit at one tile of the shared map.
#include "D2Assert.h"
struct Holder_1401F80B0;
extern Holder_1401F80B0* g_0000000141C790A8;   // 0x0000000141C790A8
extern int g_0000000141D25980;   // 0x0000000141D25980
extern int g_0000000141D2597C;   // 0x0000000141D2597C
void ApplyUnitLight(int nUnused, void* pMap, int nKind, int nX, int nY, int nCellX, int nCellY);   // 0x0000000140194450

// 0x00000001401946F0
void sub_00000001401946F0(int nUnused, int nX, int nY)
{
    const int nRow = nY + 5;
    D2_ASSERT(g_0000000141C790A8);
    char* pHolder = reinterpret_cast<char*>(g_0000000141C790A8);
    void* pMap = pHolder + 0x28;
    if (pMap)
        // nothing reads the first argument; its value is not known
        ApplyUnitLight(nX + 5 + nRow, pMap, 1, (nX - nRow) * 16 + g_0000000141D2597C, g_0000000141D25980 + (nX + 5 + nRow) * 8, nX, nY);
}
