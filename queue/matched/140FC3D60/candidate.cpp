struct Vec2_140FC3D60
{
    float v[2];

    Vec2_140FC3D60() {}
    Vec2_140FC3D60(float x, float y) 
    {
        v[0] = x;
        v[1] = y;
    }
};

struct Curve_140FC3D60
{
    char unk0x00[0x18];
    float* pValues;                         // 0x18
    unsigned int nCount;                    // 0x20

    Vec2_140FC3D60 GetRange() const;
};

// The first and the last value, or zeros when there are none.
// 0x0000000140FC3D60
Vec2_140FC3D60 Curve_140FC3D60::GetRange() const
{
    return nCount == 0 ? Vec2_140FC3D60(0.0f, 0.0f) : Vec2_140FC3D60(pValues[0], pValues[nCount - 1]);
}
