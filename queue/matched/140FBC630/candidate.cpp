struct Vec2_140FBC630
{
    float v[2];

    Vec2_140FBC630() {}
    Vec2_140FBC630(float x, float y) 
    {
        v[0] = x;
        v[1] = y;
    }
};

struct Curve_140FBC630
{
    char unk0x000[0x148];
    float* pValues;                         // 0x148
    unsigned int nCount;                    // 0x150

    Vec2_140FBC630 GetRange() const;
};

// The first and the last value, or zeros when there are none.
// 0x0000000140FBC630
Vec2_140FBC630 Curve_140FBC630::GetRange() const
{
    return nCount == 0 ? Vec2_140FBC630(0.0f, 0.0f) : Vec2_140FBC630(pValues[0], pValues[nCount - 1]);
}
