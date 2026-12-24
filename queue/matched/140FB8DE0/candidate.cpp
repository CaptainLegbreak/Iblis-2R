struct IntRect_140FB8DE0
{
    int nLeft, nTop, nRight, nBottom;

    IntRect_140FB8DE0() {}
    IntRect_140FB8DE0(const IntRect_140FB8DE0& tOther)
        : nLeft(tOther.nLeft), nTop(tOther.nTop), nRight(tOther.nRight), nBottom(tOther.nBottom) {}
};

struct FloatRect_140FB8DE0
{
    float fLeft, fTop, fRight, fBottom;
};

struct Source_140FB8DE0
{
    char unk0x00[0x8];
    unsigned int nSize;                     // 0x08
};

IntRect_140FB8DE0 sub_0000000140FBB950(const Source_140FB8DE0* pSource);   // 0x0000000140FBB950

// The retail unit was built with strict buffer checks: the stack cookie guards the integer rectangle too.
#pragma strict_gs_check(on)

// The source's rectangle scaled by one over its size.
// 0x0000000140FB8DE0
FloatRect_140FB8DE0 sub_0000000140FB8DE0(const Source_140FB8DE0* pSource)
{
    IntRect_140FB8DE0 tRect = sub_0000000140FBB950(pSource);
    float fScale = 1.0f / (float)pSource->nSize;
    FloatRect_140FB8DE0 tResult;
    tResult.fLeft = (float)tRect.nLeft * fScale;
    tResult.fTop = (float)tRect.nTop * fScale;
    tResult.fRight = (float)tRect.nRight * fScale;
    tResult.fBottom = (float)tRect.nBottom * fScale;
    return tResult;
}
