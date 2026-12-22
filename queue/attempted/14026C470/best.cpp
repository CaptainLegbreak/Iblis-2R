#include "D2Assert.h"
#include <xmmintrin.h>

struct D2DynamicPath_26C470
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    char pad08[0x40];
    unsigned int dwFlags;                   // 0x48
    char pad4C[0x260 - 0x4C];
    bool bMoving;                           // 0x260
    char pad261[0x2A8 - 0x261];
    float fVelocityX;                       // 0x2A8
    float fVelocityY;                       // 0x2AC
};

struct D2Unit_26C470
{
    unsigned int dwUnitType;                // 0x00
    char pad04[0x34];
    D2DynamicPath_26C470* pDynamicPath;     // 0x38
};

struct Vec2_26C470
{
    float x, y;
    __forceinline void Normalize()
    {
        float fLength = x * x + y * y;
        if (fLength > 1.1754943508222875e-35f)
        {
            float fInv = 1.0f / _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(fLength)));
            x *= fInv;
            y *= fInv;
        }
    }
};

static __forceinline int Sign_26C470(float f)
{
    return f < 0.0f ? -1 : (f > 0.0f);
}

// Moves the unit's path by its velocity; with bDrag and path flag 0x20 the velocity is slowed by fDrag along its
// own direction, and stopped when that would reverse it on either axis.
// 0x000000014026C470
void sub_000000014026C470(D2Unit_26C470* pUnit, bool bDrag, float fDrag)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPath_26C470* pPath = pUnit->pDynamicPath;
    unsigned int nType = pUnit->dwUnitType;
    if (nType >= 4 || nType == 2)
        pPath = nullptr;
    if (!pPath || !pPath->bMoving)
        return;

    float fVelX = pPath->fVelocityX;
    pPath->nX += (int)fVelX;
    float fVelY = pPath->fVelocityY;
    pPath->nY += (int)fVelY;

    if (!bDrag || !(pPath->dwFlags & 0x20))
        return;

    Vec2_26C470 tDir = { fVelX, fVelY };
    tDir.Normalize();
    Vec2_26C470 tNew = { fVelX, fVelY };
    tNew.x -= tDir.x * fDrag * 10485.759765625f;
    tNew.y -= tDir.y * fDrag * 10485.759765625f;
    float fNewX = tNew.x, fNewY = tNew.y;
    if (Sign_26C470(fNewX) != Sign_26C470(fVelX) || Sign_26C470(fNewY) != Sign_26C470(fVelY))
    {
        fNewX = 0.0f;
        fNewY = 0.0f;
    }
    pPath->fVelocityX = fNewX;
    pPath->fVelocityY = fNewY;
}
