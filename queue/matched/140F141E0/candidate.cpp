// 0x0000000140F141E0  tests whether the second box lies inside the first: per axis a mask that is all ones when the
// second box's maximum is not above the first's and the first box's minimum is not above the second's; every axis
// must pass.

struct Box_140F141E0
{
    float afMin[3];     // 0x00
    float afMax[3];     // 0x0C
};

// 0x0000000140F141E0
bool sub_0000000140F141E0(const Box_140F141E0* pOuter, const Box_140F141E0* pInner)
{
    int anMask[3];
    for (int i = 0; i < 3; ++i)
        anMask[i] = ((pInner->afMax[i] > pOuter->afMax[i]) - 1) & ((pOuter->afMin[i] > pInner->afMin[i]) - 1);
    for (unsigned int i = 0; i < 3; ++i)
    {
        if (!anMask[i])
            return false;
    }
    return true;
}
