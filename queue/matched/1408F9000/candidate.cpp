struct Animation_1408F9000
{
    char unk0x00[0x88];
    float fDelta;                           // 0x88
    float fPosition;                        // 0x8C
    float fRate;                            // 0x90
    float fLength;                          // 0x94
    int nIndex;                             // 0x98
    int nCount;                             // 0x9C
};

// Folds a position outside the current loop back into range, stepping the loop index.
// 0x0000000140E0AD60
static __declspec(noinline) void sub_0000000140E0AD60(Animation_1408F9000* pAnim)
{
    const float fPosition = pAnim->fPosition;
    const float fLength = pAnim->fLength;
    const int nOld = pAnim->nIndex;
    const int nCount = pAnim->nCount;
    int nIndex = nOld + (int)(fPosition / fLength);
    if (fPosition < 0.0f)
        --nIndex;
    if (nCount)
        nIndex = nIndex < 0 ? 0 : nIndex >= nCount ? nCount - 1 : nIndex;
    const int nStep = nIndex - nOld;
    if (nStep)
    {
        pAnim->nIndex = nIndex;
        pAnim->fPosition = fPosition - (float)nStep * fLength;
    }
}

// Applies the pending time step and returns the position.
// 0x0000000140E0B020
static __declspec(noinline) float sub_0000000140E0B020(Animation_1408F9000* pAnim)
{
    float fPosition = pAnim->fDelta;
    if (fPosition != 0.0f)
    {
        fPosition = fPosition * pAnim->fRate + pAnim->fPosition;
        pAnim->fPosition = fPosition;
        if (fPosition < 0.0f)
        {
            if (!pAnim->nCount || pAnim->nIndex > 0)
                sub_0000000140E0AD60(pAnim);
        }
        else if (fPosition >= pAnim->fLength)
        {
            if (!pAnim->nCount || pAnim->nIndex < pAnim->nCount - 1)
                sub_0000000140E0AD60(pAnim);
        }
        pAnim->fDelta = 0.0f;
    }
    return pAnim->fPosition;
}

struct Owner_1408F9000
{
    void* unk0x00;
    Animation_1408F9000* pAnim;             // 0x08
};

// The time left until the animation's last loop ends, or a huge value when it never ends.
// 0x00000001408F9000
float sub_00000001408F9000(Owner_1408F9000* pOwner)
{
    Animation_1408F9000* pAnim = pOwner->pAnim;
    float fResult = 0.0f;
    if (pAnim)
    {
        const float fPosition = sub_0000000140E0B020(pAnim);
        const int nCount = pAnim->nCount;
        if (nCount)
        {
            const float fRate = pAnim->fRate;
            if (fRate > 0.0f)
            {
                const int nIndex = pAnim->nIndex;
                if (nIndex < nCount)
                {
                    const float fLength = pAnim->fLength;
                    const float fLoop = fLength / fRate;
                    const float fRest = (fLength - fPosition) / fRate;
                    fResult = (float)(nCount - nIndex - 1) * fLoop + fRest;
                }
                goto Done;
            }
            if (fRate < 0.0f)
            {
                const int nIndex = pAnim->nIndex;
                if (nIndex >= 0)
                    fResult = fPosition / -fRate - pAnim->fLength / fRate * (float)nIndex;
                goto Done;
            }
        }
        fResult = 1.914088111106183e+38f;
    Done:
        return fResult;
    }
    return 0.0f;
}
