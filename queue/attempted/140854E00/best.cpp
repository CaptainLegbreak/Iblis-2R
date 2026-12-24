extern "C" float roundf(float fValue);

struct Extent2D_140854E00
{
    int aSize[2];
};

struct Extent3D_140854E00
{
    int nWidth;
    int nHeight;
    int nDepth;
};

inline int MipSize_140854E00(int nSize, float fScale, int nMip)
{
    int nScaled = static_cast<int>(static_cast<unsigned int>(roundf(static_cast<float>(nSize) * fScale))) >> nMip;
    return nScaled > 1 ? nScaled : 1;
}

struct MipExtent_140854E00
{
    Extent3D_140854E00 operator()(const Extent2D_140854E00& tSize, const float& fScale, const int& nMip) const;
};

// Scales a 2D size, takes the given mip level of it (at least 1 texel per side) and returns it with depth 1.
// 0x0000000140854E00
Extent3D_140854E00 MipExtent_140854E00::operator()(const Extent2D_140854E00& tSize, const float& fScale, const int& nMip) const
{
    Extent2D_140854E00 tCopy = tSize;
    float fFactor = fScale;
    int nLevel = nMip;
    Extent3D_140854E00 tResult;
    Extent3D_140854E00* pResult = &tResult;
    *pResult = { MipSize_140854E00(tCopy.aSize[0], fFactor, nLevel), MipSize_140854E00(tCopy.aSize[1], fFactor, nLevel), 1 };
    return tResult;
}
