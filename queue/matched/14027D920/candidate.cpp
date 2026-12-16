#include "D2Assert.h"

struct Path_14027D920 {
    unsigned char reserved[0x20];
    unsigned char nDirection;
    unsigned char reserved21[0x5F];
    float fAngle;
};

struct Unit_14027D920 {
    int type;
    unsigned char reserved[0x34];
    Path_14027D920* pPath;
};

// 0x000000014027D920
float sub_000000014027D920(Unit_14027D920* pUnit)
{
    D2_ASSERT(pUnit);
    float fValue;
    switch (pUnit->type) {
    case 2:
    case 4:
    case 5:
        fValue = (float)pUnit->pPath->nDirection;
        break;
    default:
        fValue = !pUnit->pPath ? 0.0f : pUnit->pPath->fAngle;
        break;
    }
    return 0.7853981852531433f - fValue * 0.09817477315664291f;
}
