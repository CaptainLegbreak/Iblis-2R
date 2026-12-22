#include "D2Assert.h"

struct Path_1400CA430
{
    char pad00[0xA0];
    int nStepState; // 0xA0
};
struct Unit_1400CA430
{
    int dwType; // 0x00
    char pad04[0x38 - 0x04];
    Path_1400CA430* pPath; // 0x38
};

struct Coord_1400D18B0
{
    unsigned short nX; // 0x00
    unsigned short nY; // 0x02
};
void sub_00000001400D18B0(Unit_1400CA430* pUnit, void* pContext, Coord_1400D18B0* pCoord); // 0x00000001400D18B0
int sub_00000001400CA430(Unit_1400CA430* pUnit, int nX, int nY);                           // 0x00000001400CA430

// 0x00000001400D1A10
bool sub_00000001400D1A10(Unit_1400CA430* pUnit, void* pContext, int bAdjust, unsigned short nX, unsigned short nY)
{
    // non-original: a lambda around the code; the original probably inlined a helper here
    return [&]() -> bool
    {
    bool bResult = false;
    if (bAdjust)
    {
        Coord_1400D18B0 tCoord;
        tCoord.nX = nX;
        tCoord.nY = nY;
        sub_00000001400D18B0(pUnit, pContext, &tCoord);
        D2_ASSERT(pUnit);
        D2_ASSERT(pUnit->dwType != 5);
        Path_1400CA430* pPath = pUnit->pPath;
        int nSaved = pPath->nStepState;
        bResult = sub_00000001400CA430(pUnit, tCoord.nX, tCoord.nY) != 0;
        if (!bResult && pPath->nStepState != nSaved)
            pPath->nStepState = nSaved;
    }
    if (!bResult)
        bResult = sub_00000001400CA430(pUnit, nX, nY) != 0;
    return bResult;
    }();
}
