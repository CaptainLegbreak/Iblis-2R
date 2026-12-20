struct IntRect_14103D0B0
{
    int nLeft, nTop, nRight, nBottom;

    IntRect_14103D0B0() {}
    IntRect_14103D0B0(const IntRect_14103D0B0& tOther)
        : nLeft(tOther.nLeft), nTop(tOther.nTop), nRight(tOther.nRight), nBottom(tOther.nBottom) {}
};

struct FloatRect_14103D0B0
{
    float fLeft, fTop, fRight, fBottom;
};

struct Source_14103D0B0
{
    char unk0x00[0x8];
    unsigned int nSize;                     // 0x08
};

IntRect_14103D0B0 sub_000000014103FC20(const Source_14103D0B0* pSource);   // 0x000000014103FC20

// The retail unit was built with strict buffer checks: the stack cookie guards the integer rectangle too.
#pragma strict_gs_check(on)

// The source's rectangle scaled by one over its size.
// 0x000000014103D0B0
FloatRect_14103D0B0 sub_000000014103D0B0(const Source_14103D0B0* pSource)
{
    IntRect_14103D0B0 tRect = sub_000000014103FC20(pSource);
    float fScale = 1.0f / (float)pSource->nSize;
    FloatRect_14103D0B0 tResult;
    tResult.fLeft = (float)tRect.nLeft * fScale;
    tResult.fTop = (float)tRect.nTop * fScale;
    tResult.fRight = (float)tRect.nRight * fScale;
    tResult.fBottom = (float)tRect.nBottom * fScale;
    return tResult;
}
