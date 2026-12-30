#include "D2Assert.h"

struct D2DynamicPathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
    char unk0x08[0x80 - 0x08];
    float fUnitSize;                       // 0x80
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x38 - 0x04];
    union
    {
        D2DynamicPathStrc* pPath;           // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};
struct Point16
{
    unsigned short x;                       // 0x00
    unsigned short y;                       // 0x02
};
struct Path_14028BB60
{
    char unk0x00[0x70];
    D2UnitStrc* hTarget;                    // 0x70
    char unk0x78[0x8D - 0x78];
    unsigned char nDistance;                // 0x8D
};

extern float g_00000001418B32E0[512];   // 0x00000001418B32E0
inline float Cos(int angle) { return g_00000001418B32E0[(angle + 128) & 511]; }
inline float Sin(int angle) { return g_00000001418B32E0[angle & 511]; }

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->nXPos;
        return 0;
    }
}
inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->nYPos;
        return 0;
    }
}
inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pPath;
}
inline float PATH_GetDirectionAsFloat(D2DynamicPathStrc* pPath)
{
    if (!pPath) return 0.0f; return pPath->fUnitSize;
}

// Why pPoint is __restrict: nothing else the function reads can overlap the point. The function has one call, 0x1402463C1 in
// 0x1402462A0, and its address is taken nowhere in the image. That call passes the address of a 4-byte local in the caller's
// own stack frame (rsp+0x60, the caller's first home slot), which nobody was given before. The path is the one the unit
// points to, and the target unit and its path come from there, so none of them lies in the caller's frame.
// The point a path leads to: its target's place, or a point at the path's distance in front of the target.
// 0x000000014028BB60
void sub_000000014028BB60(Point16* __restrict pPoint, Path_14028BB60* ptPath)
{
    D2_ASSERT(ptPath);
    D2_ASSERT(ptPath->hTarget);
    D2UnitStrc* hTarget = ptPath->hTarget;
    pPoint->x = UNITS_GetXPosition(hTarget);
    pPoint->y = UNITS_GetYPosition(hTarget);
    if (ptPath->nDistance)
    {
        const unsigned char nDistance = ptPath->nDistance;
        const unsigned char nDirection = (unsigned char)(int)PATH_GetDirectionAsFloat(UNITS_GetDynamicPath(hTarget));
        const int nAngle = (8 * nDirection - (ptPath->nDistance << 8)) & 511;
        const float fDistance = (float)ptPath->nDistance;
        pPoint->x += (int)(Cos(nAngle) * fDistance);
        pPoint->y += (int)(Sin(nAngle) * fDistance);
    }
}
