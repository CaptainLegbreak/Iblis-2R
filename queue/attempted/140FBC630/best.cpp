struct Range_140FBC630
{
    float aValues[2];
};

struct Curve_140FBC630
{
    char pad000[0x148];
    float* pKeys;                           // 0x148
    unsigned int nKeys;                     // 0x150

    Range_140FBC630 sub_0000000140FBC630();
};

// 0x0000000140FBC630
Range_140FBC630 Curve_140FBC630::sub_0000000140FBC630()
{
    Range_140FBC630 tRange;
    if (nKeys == 0)
    {
        tRange = Range_140FBC630();
    }
    else
    {
        tRange.aValues[0] = pKeys[0];
        tRange.aValues[1] = pKeys[nKeys - 1];
    }
    const Range_140FBC630& rRange = tRange;
    return Range_140FBC630(rRange);
}
