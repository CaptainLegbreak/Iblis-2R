#include "D2Assert.h"

struct Path_140236A90 {
    unsigned char reserved[0x20];
    unsigned char nDirection;
    unsigned char reserved21[0x5F];
    float fAngle;
};

struct Unit_140236A90 {
    int type;
    unsigned char reserved[0x34];
    Path_140236A90* pPath;
};

// 0x0000000140236A90
float sub_0000000140236A90(Unit_140236A90* pUnit)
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
