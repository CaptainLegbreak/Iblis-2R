#include "D2Assert.h"

struct Path_1400B35C0
{
    char pad00[0xA0];
    int nStepState; // 0xA0
};
struct Unit_1400B2E80
{
    int dwType; // 0x00
    char pad04[0x38 - 0x04];
    Path_1400B35C0* pPath; // 0x38
};

struct Coord_1400BA1B0
{
    unsigned short nX; // 0x00
    unsigned short nY; // 0x02

    Coord_1400BA1B0() : nX(0), nY(0) {}
};
void sub_00000001400BA1B0(Unit_1400B2E80* pUnit, void* pContext, Coord_1400BA1B0* pCoord);   // 0x00000001400BA1B0
int sub_00000001400B35C0(Unit_1400B2E80* pUnit, int nX, int nY);                           // 0x00000001400B35C0

// 0x00000001400BA410
bool sub_00000001400BA410(Unit_1400B2E80* pUnit, void* pContext, int bAdjust, int nX, int nY)
{
    // non-original: a lambda around the code; the original probably inlined a helper here
    return [&]() -> bool
    {
        bool bResult = false;
        if (bAdjust)
        {
            Coord_1400BA1B0 tCoord;
            sub_00000001400BA1B0(pUnit, pContext, &tCoord);
            D2_ASSERT(pUnit);
            D2_ASSERT(pUnit->dwType != 5);
            Path_1400B35C0* pPath = pUnit->pPath;
            int nSaved = pPath->nStepState;
            bResult = sub_00000001400B35C0(pUnit, nX, nY) != 0;
            if (!bResult && pPath->nStepState != nSaved)
                pPath->nStepState = nSaved;
        }
        if (!bResult)
            bResult = sub_00000001400B35C0(pUnit, nX, nY) != 0;
        return bResult;
    }();
}
