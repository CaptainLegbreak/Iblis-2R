extern "C" unsigned char _BitScanForward(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanForward)

struct Direction_1405FC1C0
{
    unsigned int nCount;                    // 0x00
};
extern const Direction_1405FC1C0 g_00000001415CBD10[];   // 0x00000001415CBD10

// What a sprite is drawn with, as far as its hash needs it.
struct CelContext_140C26350
{
    char pad00[8];
    unsigned char nFlags;                   // 0x08
    char pad09[3];
    int nUnitType;                          // 0x0C
    char pad10[4];
    int nTileType;                          // 0x14
    char pad18[0x40];
    unsigned int nDirection;                // 0x58
    int nTileFlags;                         // 0x5C
};
struct CelFile_140C26520
{
    unsigned char nFlags;                   // 0x00
    char pad01[0x13];
    unsigned int nDirections;               // 0x14
};

__forceinline unsigned int GetFileDirection(unsigned int nDirection, unsigned int nDirections)
{
    unsigned long nLevel = 0;
    if (nDirections)
    {
        _BitScanForward(&nLevel, nDirections);
        ++nLevel;
    }
    return g_00000001415CBD10[nLevel * 64ull + nDirection].nCount;
}

// The direction a sprite is drawn in, in the steps that its kind is kept in; the step goes out through pStep.
// 0x0000000140C26520
int sub_0000000140C26520(const CelContext_140C26350* pContext, unsigned int* pStep, const CelFile_140C26520* pFile)
{
    unsigned int nDirection = 0;
    *pStep = 0;
    switch (pContext->nUnitType)
    {
    case 0:
        *pStep = 8;
        if (pContext->nTileType == 0 || pContext->nTileType == 17)
            *pStep = 1;
        else if (pContext->nTileFlags & 2)
            *pStep = 1;
        if (!(pFile->nFlags & 1))
            nDirection = GetFileDirection(pContext->nDirection, pFile->nDirections);
        break;
    case 1:
        if (!(pFile->nFlags & 1))
        {
            if (pFile->nDirections == 8)
                *pStep = 4;
            else
                *pStep = 1;
            nDirection = GetFileDirection(pContext->nDirection, pFile->nDirections);
        }
        break;
    default:
        *pStep = 1;
        if (pContext->nUnitType == 2)
        {
            nDirection = 0;
            break;
        }
        if (pContext->nUnitType == 6 && pContext->nFlags & 2 || pContext->nUnitType == 4 || pContext->nUnitType == 3)
        {
            if (pContext->nUnitType == 4)
            {
                nDirection = pContext->nDirection;
                break;
            }
            if (!(pFile->nFlags & 1))
                nDirection = GetFileDirection(pContext->nDirection, pFile->nDirections);
        }
    }
    if (*pStep == 0)
        return 0;
    return nDirection / *pStep;
}
