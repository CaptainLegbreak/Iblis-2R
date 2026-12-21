// The size of a mip level: the base size scaled and rounded, then halved level + 1 times; depth 1.
#pragma strict_gs_check(on)
extern "C" double __cdecl pow(double x, double y);
extern "C" float __cdecl roundf(float x);

struct Size2_1409A1D40
{
    int nWidth;
    int nHeight;
};

struct Size3_1409A1D40
{
    int nWidth;
    int nHeight;
    int nDepth;
};

struct Object_1409A1D40
{
    Size3_1409A1D40 GetLevelSize(Size2_1409A1D40 tSize, float fScale, const int& nLevel) const;
};

// 0x00000001409A1D40
Size3_1409A1D40 Object_1409A1D40::GetLevelSize(Size2_1409A1D40 tSize, float fScale, const int& nLevel) const
{
    double fFactor = pow(0.5, nLevel + 1);
    Size3_1409A1D40 tResult;
    tResult.nWidth = (int)((int)(unsigned int)roundf(tSize.nWidth * fScale) * fFactor);
    tResult.nHeight = (int)((int)(unsigned int)roundf(tSize.nHeight * fScale) * fFactor);
    tResult.nDepth = 1;
    return tResult;
}
