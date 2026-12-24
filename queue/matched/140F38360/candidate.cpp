struct Vec2_140F38360
{
    float v[2];

    Vec2_140F38360() {}
    Vec2_140F38360(float x, float y) 
    {
        v[0] = x;
        v[1] = y;
    }
};

struct Curve_140F38360
{
    char unk0x000[0x148];
    float* pValues;                         // 0x148
    unsigned int nCount;                    // 0x150

    Vec2_140F38360 GetRange() const;
};

// The first and the last value, or zeros when there are none.
// 0x0000000140F38360
Vec2_140F38360 Curve_140F38360::GetRange() const
{
    return nCount == 0 ? Vec2_140F38360(0.0f, 0.0f) : Vec2_140F38360(pValues[0], pValues[nCount - 1]);
}
