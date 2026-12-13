extern "C" float roundf(float fValue);

struct Point_140855120
{
    int nX;
    int nY;
};

struct ScaledPoint_140855120
{
    unsigned nX;                    // 0x00
    unsigned nY;                    // 0x04
    int nValid;                     // 0x08
};

// 0x0000000140855120
// Scales a point packed as two ints (x low, y high) by fScale, rounding each coordinate to the nearest whole number.
ScaledPoint_140855120 sub_0000000140855120(unsigned long long nPoint, float fScale)
{
    ScaledPoint_140855120 tResult;
    tResult.nX = (unsigned)roundf((float)(int)nPoint * fScale);
    tResult.nY = (unsigned)roundf((float)(int)(nPoint >> 32) * fScale);
    tResult.nValid = 1;
    return tResult;
}
