// Ported from D2R 93847 0x000000014034D5C0 by tools/port93847.py (pair: same code, exact). The 93847 comments below are kept.
static __forceinline const int& ClampFrame(const int& value, const int& low, const int& high)
{
    return value < low ? low : value <= high ? value : high;
}

struct D2UnitStrc
{
    unsigned char pad0000[0x5C];
    int nCurrentFramePrecise;
    int nPreviousFramePrecise;
    int nFrameCountPrecise;
    short nAnimationSpeed;
    unsigned char pad006A[0x128 - 0x6A];
    unsigned int secondaryFlags;
};

static constexpr unsigned int AnimationLimitFlag = 1u << 27;

// 0x0000000140238B90
void UNITS_AdvanceAndClampAnimation(D2UnitStrc* pUnit, float fStep)
{
    const int nSpeed = pUnit->nAnimationSpeed;
    const int nFrameCount = pUnit->nFrameCountPrecise;
    pUnit->nPreviousFramePrecise = pUnit->nCurrentFramePrecise;
    pUnit->nCurrentFramePrecise += static_cast<int>(static_cast<long long>(nSpeed * fStep));
    const int nNextFrame = pUnit->nCurrentFramePrecise;
    const auto nFlags = pUnit->secondaryFlags;
    pUnit->secondaryFlags = nNextFrame + nSpeed >= nFrameCount
        ? nFlags | AnimationLimitFlag : nFlags & ~AnimationLimitFlag;
    const int nLastFrame = nFrameCount - 1;
    pUnit->nCurrentFramePrecise = ClampFrame(pUnit->nCurrentFramePrecise, 0, nLastFrame);
}




