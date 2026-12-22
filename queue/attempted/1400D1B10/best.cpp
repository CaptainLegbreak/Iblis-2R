#include "D2Assert.h"
struct Path_1400D1B10
{
    char unk0x00[0xA0];
    int nValue;                     // 0xA0
};
struct Unit_1400D1B10
{
    int nType;                      // 0x00
    char unk0x04[0x34];
    Path_1400D1B10* pPath;          // 0x38
};
void sub_00000001400D18B0(Unit_1400D1B10* pUnit, void* pArg, int* pOut); // 0x1400D18B0
int sub_00000001400CAC20(Unit_1400D1B10* pUnit, int nArg, int nArg2); // 0x1400CAC20

// 0x1400D1B10
bool sub_00000001400D1B10(Unit_1400D1B10* pUnit, void* pArg, int bFirst, int nArg, int nArg2)
{
    bool bResult = false;
    if (bFirst) {
        int nOut = 0;
        sub_00000001400D18B0(pUnit, pArg, &nOut);
        D2_ASSERT(pUnit);
        D2_ASSERT(pUnit->nType != 5);
        Path_1400D1B10* pPath = pUnit->pPath;
        int nSaved = pPath->nValue;
        bResult = sub_00000001400CAC20(pUnit, nArg, nArg2) != 0;
        if (!bResult && pPath->nValue != nSaved)
            pPath->nValue = nSaved;
    }
    if (!bResult)
        bResult = sub_00000001400CAC20(pUnit, nArg, nArg2) != 0;
    return bResult;
}
