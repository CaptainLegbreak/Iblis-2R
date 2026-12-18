struct D2UnitStrc
{
    unsigned char pad0000[0x5C];
    int nCurrentFramePrecise;
    int nPreviousFramePrecise;
    int nFrameCountPrecise;
    short nAnimationSpeed;
    unsigned char pad006A[0x128 - 0x6A];
    unsigned int dwFlagsEx;
};

static constexpr unsigned int AnimationLimitFlag = 1u << 27;

// 0x000000014034D6B0
void UNITS_AdvanceAndWrapAnimation(D2UnitStrc* pUnit, int nStart, int nEnd, float fStep)
{
    const int nSpeed = pUnit->nAnimationSpeed;
    pUnit->nPreviousFramePrecise = pUnit->nCurrentFramePrecise;
    const int nStartPrecise = static_cast<int>(static_cast<unsigned int>(nStart) << 8);
    const int nEndPrecise = static_cast<int>(static_cast<unsigned int>(nEnd) << 8);
    pUnit->nCurrentFramePrecise += static_cast<int>(static_cast<long long>(nSpeed * fStep));
    const int nCurrent = pUnit->nCurrentFramePrecise;
    const auto nFlags = pUnit->dwFlagsEx;
    pUnit->dwFlagsEx = nCurrent + nSpeed >= pUnit->nFrameCountPrecise
        ? nFlags | AnimationLimitFlag : nFlags & ~AnimationLimitFlag;
    if (nCurrent >= nEndPrecise)
        pUnit->nCurrentFramePrecise = nStartPrecise + (nCurrent - nStartPrecise) % (nEndPrecise - nStartPrecise);
}
