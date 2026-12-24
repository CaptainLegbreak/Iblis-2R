extern "C" float roundf(float fValue);

struct Point_1407E3F70
{
    int nX;
    int nY;
};

struct ScaledPoint_1407E3F70
{
    unsigned nX;                    // 0x00
    unsigned nY;                    // 0x04
    int nValid;                     // 0x08
};

// 0x00000001407E3F70
// Scales a point packed as two ints (x low, y high) by fScale, rounding each coordinate to the nearest whole number.
ScaledPoint_1407E3F70 sub_00000001407E3F70(unsigned long long nPoint, float fScale)
{
    ScaledPoint_1407E3F70 tResult;
    tResult.nX = (unsigned)roundf((float)(int)nPoint * fScale);
    tResult.nY = (unsigned)roundf((float)(int)(nPoint >> 32) * fScale);
    tResult.nValid = 1;
    return tResult;
}
