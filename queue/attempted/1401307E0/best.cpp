#include "D2Assert.h"

// MISSILE_CltDoCommon (D2Client/UNIT/Missile.cpp): advances a client missile's animation by the frame step, then its path.
// After Iblis-Codex's MISSILE_CltDoCommon; this build takes the step as a float and keeps the hit and frame countdown elsewhere.

extern "C" float ceilf(float); // 0x1415A72F8

struct D2DynamicPathStrc
{
    char _unk0x00[0xA0];
    int bCollisionValid;                    // 0xA0
};

struct D2MissileDataStrc
{
    char _unk0x00[0x0A];
    short nFrames;                          // 0x0A
    char _unk0x0C[0x10 - 0x0C];
    short nTotalFrames;                     // 0x10
    char _unk0x12[0x14 - 0x12];
    float flCurrentFrame;                   // 0x14
};

struct D2GfxStateStrc
{
    unsigned int dwFlags;                   // 0x00
};

struct D2GfxInfoStrc
{
    char _unk0x00[0x448];
    D2GfxStateStrc* pState;                 // 0x448
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x10 - 0x08];
    D2MissileDataStrc* pMissileData;        // 0x10
    char _unk0x18[0x38 - 0x18];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
    char _unk0x40[0x5C - 0x40];
    int nCurrentFramePrecise;               // 0x5C
    int nPreviousFramePrecise;              // 0x60
    int nFrameCountPrecise;                 // 0x64
    short nAnimationSpeed;                  // 0x68
    char _unk0x6A[0x78 - 0x6A];
    D2GfxInfoStrc* pGfxInfo;                // 0x78
    char _unk0x80[0x128 - 0x80];
    unsigned int secondaryFlags;            // 0x128
    char _unk0x12C[0x1BD - 0x12C];
    unsigned char nDataSet;                 // 0x1BD
};

struct Record_1400DD730
{
    char _unk0x00[0x15D];
    unsigned char nInitSteps;               // 0x15D
    char _unk0x15E[0x15F - 0x15E];
    unsigned char nLoopAnim;                // 0x15F
    char _unk0x160[0x1A0 - 0x160];
    unsigned char nAnimLen;                 // 0x1A0
    char _unk0x1A1[0x1A8 - 0x1A1];
    unsigned char nSubLoop;                 // 0x1A8
    unsigned char nRunFrame;                // 0x1A9
    unsigned char nSubStop;                 // 0x1AA
};

static constexpr unsigned int AnimationLimitFlag = 1u << 27;

Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
void UNITS_AdvanceAndClampAnimation(D2UnitStrc* pUnit, float fStep);   // 0x000000014027FB30
void sub_000000014028D5F0(D2UnitStrc* pUnit, float fStep, bool bArg3, int nArg4);   // 0x000000014028D5F0

inline int MISSILE_GetCurrentFrame(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
    {
        return 0;
    }
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
    {
        return 0;
    }
    return (int)ceilf(pData->flCurrentFrame / 40.0f);
}

inline int MISSILE_GetActivateFrame(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
    {
        return 0;
    }
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
    {
        return 0;
    }
    return pData->nFrames;
}

inline int MISSILE_GetRemainingFrames(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
    {
        return 0;
    }
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
    {
        return 0;
    }
    return pData->nTotalFrames - (int)ceilf(pData->flCurrentFrame / 40.0f);
}

inline int GFXUTIL_IsMotionBlocked(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->pGfxInfo)
    {
        D2GfxStateStrc* pState = pUnit->pGfxInfo->pState;
        if (pState && (pState->dwFlags & 9) == 1)
        {
            return 1;
        }
    }
    return 0;
}

inline int UNITS_GetAnimationLimitFlag(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        return (pUnit->secondaryFlags >> 27) & 1;
    }
    return 0;
}

static __forceinline void UNITS_AdvanceAndLoopAnimation(D2UnitStrc* pUnit, float fStep)
{

    pUnit->nPreviousFramePrecise = pUnit->nCurrentFramePrecise;
    pUnit->nCurrentFramePrecise += static_cast<int>(static_cast<long long>((pUnit->nAnimationSpeed) * fStep));
    const int nCurrent = pUnit->nCurrentFramePrecise;
    const auto nFlags = pUnit->secondaryFlags;
    pUnit->secondaryFlags = nCurrent + (pUnit->nAnimationSpeed) >= pUnit->nFrameCountPrecise
        ? nFlags | AnimationLimitFlag : nFlags & ~AnimationLimitFlag;
    if (nCurrent >= pUnit->nFrameCountPrecise)
    {
        pUnit->nCurrentFramePrecise = nCurrent % pUnit->nFrameCountPrecise;
    }
}

static __forceinline void UNITS_AdvanceAndWrapAnimation(D2UnitStrc* pUnit, int nStart, int nEnd, float fStep)
{
    const int nSpeed = pUnit->nAnimationSpeed;
    pUnit->nPreviousFramePrecise = pUnit->nCurrentFramePrecise;
    const int nStartPrecise = static_cast<int>(static_cast<unsigned int>(nStart) << 8);

    pUnit->nCurrentFramePrecise += static_cast<int>(static_cast<long long>(nSpeed * fStep));
    const int nCurrent = pUnit->nCurrentFramePrecise;
    const auto nFlags = pUnit->secondaryFlags;
    pUnit->secondaryFlags = nCurrent + nSpeed >= pUnit->nFrameCountPrecise
        ? nFlags | AnimationLimitFlag : nFlags & ~AnimationLimitFlag;
    if (nCurrent >= (static_cast<int>(static_cast<unsigned int>(nEnd) << 8)))
    {
        pUnit->nCurrentFramePrecise = nStartPrecise + (nCurrent - nStartPrecise) % ((static_cast<int>(static_cast<unsigned int>(nEnd) << 8)) - nStartPrecise);
    }
}

inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline void UNITS_ClearFlag40000(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        pUnit->secondaryFlags &= ~0x40000;
    }
}

// 0x00000001401307E0
void sub_00000001401307E0(D2UnitStrc* pMissile, float fStep)
{
    unsigned char nDataSet;
    int nClassId;
    if (!pMissile)
    {
        nDataSet = 0;
        nClassId = -1;
    }
    else
    {
        nDataSet = pMissile->nDataSet;
        nClassId = pMissile->dwClassId;
    }
    Record_1400DD730* pRecord = sub_00000001400DD730(nDataSet, nClassId);

    if (!pRecord)
    {
        return;
    }

    const int bActive = MISSILE_GetCurrentFrame(pMissile) <= MISSILE_GetActivateFrame(pMissile);
    if (bActive && MISSILE_GetRemainingFrames(pMissile) > pRecord->nInitSteps)
    {
        UNITS_ClearFlag40000(pMissile);
    }

    if (GFXUTIL_IsMotionBlocked(pMissile))
    {
        return;
    }

    if (bActive)
    {
        if (!pRecord->nLoopAnim)
        {
            if (!UNITS_GetAnimationLimitFlag(pMissile))
            {
                UNITS_AdvanceAndClampAnimation(pMissile, fStep);
            }
        }
        else if (pRecord->nSubLoop)
        {

            if (MISSILE_GetCurrentFrame(pMissile) <= pRecord->nAnimLen - (pRecord->nSubStop) + 1)
            {
                UNITS_AdvanceAndLoopAnimation(pMissile, fStep);
            }
            else
            {
                UNITS_AdvanceAndWrapAnimation(pMissile, pRecord->nRunFrame, (pRecord->nSubStop), fStep);
            }
        }
        else
        {
            UNITS_AdvanceAndLoopAnimation(pMissile, fStep);
        }
    }

    if (UNITS_GetDynamicPath(pMissile)->bCollisionValid)
    {
        sub_000000014028D5F0(pMissile, fStep, true, 0);
    }
}
