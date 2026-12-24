#include "D2Assert.h"
struct D2LevelMapping { int nType; int nMinimum; int nMaximum; int nBase; int nSpecialBase; };
extern const D2LevelMapping g_0000000141644C90[10]; // 0x0000000141644C90
struct D2LevelContext { char unknown[0x1F8]; int nLevelId; };
// 0x00000001402BB090
int sub_00000001402BB090(D2LevelContext* pContext, int nType, int nValue)
{
    D2_ASSERT(nType == 48 || nType == 49);
    int nLevel = pContext->nLevelId;
    const D2LevelMapping* pMapping = g_0000000141644C90;
    for (;;)
    {
        if (nType == pMapping->nType && nValue >= pMapping->nMinimum && nValue <= pMapping->nMaximum)
        {
            if (nLevel == 117) return pMapping->nSpecialBase - pMapping->nMinimum + nValue;
            return pMapping->nBase - pMapping->nMinimum + nValue;
        }
        ++pMapping;
        // non-original: signed address comparison reproduces the retail iterator branch; both addresses are user-space pointers below INT64_MAX.
        D2_ASSERT(reinterpret_cast<__int64>(pMapping) < reinterpret_cast<__int64>(g_0000000141644C90 + 10));
    }
}
