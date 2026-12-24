// 0x000000014104F9C0  tests whether two boxes overlap: per axis a mask that is all ones when each box's minimum is
// below the other's maximum; every axis must pass.

struct Box_14104F9C0
{
    float afMin[3];     // 0x00
    float afMax[3];     // 0x0C
};

// 0x000000014104F9C0
bool sub_000000014104F9C0(const Box_14104F9C0* pFirst, const Box_14104F9C0* pSecond)
{
    int anMask[3];
    for (int i = 0; i < 3; ++i)
        anMask[i] = ((pFirst->afMin[i] >= pSecond->afMax[i]) - 1) & ((pSecond->afMin[i] >= pFirst->afMax[i]) - 1);
    for (unsigned int i = 0; i < 3; ++i)
    {
        if (!anMask[i])
            return false;
    }
    return true;
}
