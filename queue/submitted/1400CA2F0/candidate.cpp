struct Motion_1400CA2F0
{
    unsigned int nFlags;        // 0x00
    int nVelocityX;             // 0x04
    int nVelocityY;             // 0x08
    int nHeight;                // 0x0C
    int nOffsetX;               // 0x10
    int nOffsetY;               // 0x14
    int nVelocityZ;             // 0x18
    char unk0x1C[0x24 - 0x1C];
    int nGravity;               // 0x24
    char unk0x28[0x48 - 0x28];
    float fDuration;            // 0x48
};

struct Path_1400CA2F0
{
    char unk0x000[0x448];
    Motion_1400CA2F0* pMotion;  // 0x448
};

struct Unit_1400CA2F0
{
    char unk0x00[0x78];
    Path_1400CA2F0* pPath;      // 0x78
};

// Starts a vertical arc for the unit: sets the start height, clears the planar motion, and picks the launch speed
// that brings it back down after the given number of frames under its gravity (default gravity when none is set).
// 0x00000001400CA2F0
void sub_00000001400CA2F0(Unit_1400CA2F0* pUnit, int nHeight, int nFrames)
{
    if (!pUnit || !pUnit->pPath)
        return;
    Motion_1400CA2F0* pMotion = pUnit->pPath->pMotion;
    if (!pMotion)
        return;
    pMotion->nFlags |= 2;
    int nCount = nFrames > 1 ? nFrames : 1;
    int nGravity = pMotion->nGravity;
    nHeight <<= 11;
    pMotion->nHeight = nHeight;
    pMotion->fDuration = (float)(nCount * 40);
    pMotion->nVelocityX = 0;
    pMotion->nVelocityY = 0;
    if (!nGravity)
    {
        nGravity = -0x1000;
        pMotion->nGravity = nGravity;
    }
    pMotion->nOffsetX = 0;
    pMotion->nOffsetY = 0;
    pMotion->nVelocityZ = (-nHeight - (nFrames > 1 ? nFrames : 1) * (nFrames > 1 ? nFrames : 1) * nGravity / 2) / nCount;
}
