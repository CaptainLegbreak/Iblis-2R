#include "D2Assert.h"

struct D2GfxMotionStrc
{
    unsigned int dwFlags;                   // 0x00
    int nX;                                 // 0x04
    int nY;                                 // 0x08
    int nZ;                                 // 0x0C
    int nVelocityX;                         // 0x10
    int nVelocityY;                         // 0x14
    int nVelocityZ;                         // 0x18
    int nAccelerationX;                     // 0x1C
    int nAccelerationY;                     // 0x20
    int nAccelerationZ;                     // 0x24
    int nTargetX;                           // 0x28
    int nTargetY;                           // 0x2C
    int nTargetZ;                           // 0x30
    int nOffsetX;                           // 0x34
    int nOffsetY;                           // 0x38
    int nOffsetZ;                           // 0x3C
    int nBounces;                           // 0x40
    int nBouncePercent;                     // 0x44
    float fDuration;                        // 0x48
    int nFloorZ;                            // 0x4C
};

struct D2UnitGfxDataStrc
{
    char _unk0x00[0x448];
    D2GfxMotionStrc* pMotion;               // 0x448
};

struct D2UnitStrc
{
    int type;                               // 0x00
    int classId;                            // 0x04
    int id;                                 // 0x08
    int mode;                               // 0x0C
    char _unk0x10[0x78 - 0x10];
    D2UnitGfxDataStrc* p78Holder;           // 0x78
};

struct Unit;
struct Unit_140067500;
Unit* sub_0000000140067500(Unit_140067500* pUnit);   // 0x0000000140067500
void GFX_GetUnitCelOffsets(D2UnitStrc* pUnit, unsigned char nComponent, int* pX, int* pY);   // 0x00000001400CB560

// The helpers defined inline have no call here: the link inlined them (Debug names no more than their addresses).
inline D2GfxMotionStrc* GetMotion(D2UnitStrc* pUnit)
{
    if (!pUnit || !pUnit->p78Holder)
        return nullptr;
    return pUnit->p78Holder->pMotion;
}

inline int UNITS_GetType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->type;
}
inline int UNITS_GetMode(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->mode;
}

inline int GetMotionOffsetX(D2UnitStrc* pUnit)
{
    D2GfxMotionStrc* pMotion = GetMotion(pUnit);
    if (pMotion)
        return pMotion->nOffsetX;
    return 0;
}

inline int GetMotionOffsetZ(D2UnitStrc* pUnit)
{
    D2GfxMotionStrc* pMotion = GetMotion(pUnit);
    if (pMotion)
        return pMotion->nOffsetZ;
    return 0;
}

inline void ScreenToGame(int* pX, int* pY)
{
    const int nX = *pX;
    const int nY = *pY;
    *pX = (nX + nY * 2) >> 5;
    *pY = (nY * 2 - nX) >> 5;
}

inline void GameToScreen(int* pX, int* pY)
{
    const int nX = *pX;
    const int nY = *pY;
    *pX = (nX - nY) >> 1;
    *pY = (nY + nX) >> 2;
}

// Moves a unit's own motion on by one frame: speed, fall, bounce, follow and end, then the offsets it is drawn at.
// 0x00000001400B2710
void sub_00000001400B2710(D2UnitStrc* pUnit, float fFrames)
{
    D2GfxMotionStrc* pMotion = GetMotion(pUnit);
    if (!pMotion)
        return;
    if (pMotion->dwFlags & 1)
        return;
    pMotion->nX += (int)((float)pMotion->nVelocityX * fFrames);
    pMotion->nVelocityX += (int)((float)pMotion->nAccelerationX * fFrames);
    pMotion->nY += (int)((float)pMotion->nVelocityY * fFrames);
    pMotion->nVelocityY += (int)((float)pMotion->nAccelerationY * fFrames);
    pMotion->nZ += (int)((float)pMotion->nVelocityZ * fFrames);
    pMotion->nVelocityZ += (int)((float)pMotion->nAccelerationZ * fFrames);
    if (pMotion->dwFlags & 0x40)
    {
        if (pMotion->nZ < pMotion->nFloorZ)
        {
            pMotion->dwFlags |= 1;
            pMotion->nX = 0;
            pMotion->nY = 0;
        }
    }
    else if (pMotion->dwFlags & 2)
    {
        if (pMotion->fDuration > 0.0f)
        {
            pMotion->fDuration -= 40.0f * fFrames;
        }
        else
        {
            pMotion->dwFlags |= 1;
            pMotion->nX = 0;
            pMotion->nY = 0;
        }
    }
    if (pMotion->dwFlags & 4)
    {
        if (pMotion->nZ >> 11 <= pMotion->nTargetZ)
        {
            pMotion->nVelocityZ = -(pMotion->nVelocityZ * pMotion->nBouncePercent) / 100;
            pMotion->nZ = pMotion->nTargetZ;
            if (pMotion->nBounces != 0)
                --pMotion->nBounces;
            else
                pMotion->dwFlags |= 1;
        }
    }
    else if (pMotion->dwFlags & 0x10)
    {
        D2UnitStrc* hSourceUnit = (D2UnitStrc*)sub_0000000140067500((Unit_140067500*)pUnit);
        if (hSourceUnit)
        {
            int nX = 0;
            int nZ = 0;
            unsigned char nComponent = 8;
            switch (UNITS_GetType(pUnit))
            {
            case 1:
                nComponent = 14;
                break;
            case 3:
                D2_ASSERT(hSourceUnit->type == 1);
                if (hSourceUnit->mode == 0 || hSourceUnit->mode == 12)
                    return;
                nComponent = 14;
                break;
            }
            GFX_GetUnitCelOffsets(hSourceUnit, nComponent, &nX, &nZ);
            pMotion->nOffsetX = nX;
            pMotion->nOffsetZ = nZ;
            if (UNITS_GetType(pUnit) == 3)
                pMotion->nOffsetZ += 10;
            pMotion->nOffsetX += GetMotionOffsetX(hSourceUnit);
            pMotion->nOffsetZ += GetMotionOffsetZ(hSourceUnit);
            pMotion->nX = pMotion->nOffsetX;
            pMotion->nY = pMotion->nOffsetY;
            ScreenToGame(&pMotion->nX, &pMotion->nY);
            pMotion->nZ = -(pMotion->nOffsetZ << 11);
        }
    }
    else if (!(pMotion->dwFlags & 0x20) && pMotion->nX >> 11 <= pMotion->nTargetX && pMotion->nY >> 11 <= pMotion->nTargetY && pMotion->nZ >> 11 <= pMotion->nTargetZ)
    {
        pMotion->nX = pMotion->nTargetX << 11;
        pMotion->nY = pMotion->nTargetY << 11;
        pMotion->nZ = pMotion->nTargetZ << 11;
        pMotion->dwFlags |= 1;
    }
    else if (pMotion->dwFlags & 0x20 && pMotion->nX >> 11 >= pMotion->nTargetX && pMotion->nY >> 11 >= pMotion->nTargetY && pMotion->nZ >> 11 >= pMotion->nTargetZ)
    {
        pMotion->nX = pMotion->nTargetX << 11;
        pMotion->nY = pMotion->nTargetY << 11;
        pMotion->nZ = pMotion->nTargetZ << 11;
        pMotion->dwFlags |= 1;
    }
    if (!(pMotion->dwFlags & 0x10))
    {
        pMotion->nOffsetX = pMotion->nX >> 11;
        pMotion->nOffsetY = pMotion->nY >> 11;
        GameToScreen(&pMotion->nOffsetX, &pMotion->nOffsetY);
        pMotion->nOffsetZ = -(pMotion->nZ >> 11);
    }
}
