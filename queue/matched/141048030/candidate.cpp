struct Vec2_141048030
{
    float v[2];

    Vec2_141048030() {}
    Vec2_141048030(float x, float y) 
    {
        v[0] = x;
        v[1] = y;
    }
};

struct Curve_141048030
{
    char unk0x00[0x18];
    float* pValues;                         // 0x18
    unsigned int nCount;                    // 0x20

    Vec2_141048030 GetRange() const;
};

// The first and the last value, or zeros when there are none.
// 0x0000000141048030
Vec2_141048030 Curve_141048030::GetRange() const
{
    return nCount == 0 ? Vec2_141048030(0.0f, 0.0f) : Vec2_141048030(pValues[0], pValues[nCount - 1]);
}
