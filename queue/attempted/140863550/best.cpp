extern "C" float __cdecl sqrtf(float fValue);
#pragma intrinsic(sqrtf)
extern "C" float __cdecl roundf(float fValue);

struct Extent_140863550
{
    unsigned int nWidth;        // 0x00
    unsigned int nHeight;       // 0x04
};

// A width, height and depth.
struct Size_140863550
{
    unsigned int aSize[3];
};

// The square size for an extent: the scaled width plus twice the scaled height, over the square root of two,
// rounded up to a multiple of 144 (at least 1); depth 1.
// 0x0000000140863550
Size_140863550 sub_0000000140863550(void* pThis, const Extent_140863550* pExtent, const float* pScale)
{
    const Extent_140863550 tExtent = *pExtent;
    const float fScale = *pScale;
    const float fRoot2 = sqrtf(2.0f);
    const unsigned int nHeight = static_cast<unsigned int>(roundf(static_cast<float>(static_cast<int>(tExtent.nHeight)) * fScale));
    const unsigned int nWidth = static_cast<unsigned int>(roundf(static_cast<float>(static_cast<int>(tExtent.nWidth)) * fScale));
    const float fDiagonal = static_cast<float>(nHeight * 2) / fRoot2 + static_cast<float>(nWidth) / fRoot2;
    unsigned int nSide = (static_cast<unsigned int>(fDiagonal) + 0x8F) / 144 * 144;
    Size_140863550 tSize;
    tSize.aSize[2] = 1;
    const int nClamped = static_cast<int>(nSide) > 1 ? static_cast<int>(nSide) : 1;
    tSize.aSize[0] = nClamped;
    tSize.aSize[1] = nClamped;
    return tSize;
}
