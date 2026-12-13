struct Size_1402202F0
{
    int nX;     // 0x00
    int nY;     // 0x04
};

inline Size_1402202F0 operator-(const Size_1402202F0& tLeft, const Size_1402202F0& tRight)
{
    Size_1402202F0 tResult;
    tResult.nX = tLeft.nX - tRight.nX;
    tResult.nY = tLeft.nY - tRight.nY;
    return tResult;
}

inline Size_1402202F0 operator+(const Size_1402202F0& tLeft, int nValue)
{
    Size_1402202F0 tResult;
    tResult.nX = tLeft.nX + nValue;
    tResult.nY = tLeft.nY + nValue;
    return tResult;
}

class Area_1402202F0
{
public:
    unsigned char pad000[0x628];
    Size_1402202F0 tEnd;    // 0x628

    Size_1402202F0 sub_0000000140223650();   // 0x0000000140223650
    Size_1402202F0 sub_00000001402202F0();
};

// Inclusive extent from the origin to the far corner.
// 0x00000001402202F0
Size_1402202F0 Area_1402202F0::sub_00000001402202F0()
{
    Size_1402202F0 tOrigin = sub_0000000140223650();
    return tEnd - tOrigin + 1;
}
