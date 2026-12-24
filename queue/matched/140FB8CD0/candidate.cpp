struct Vec2_140FB8CD0
{
    float fX;
    float fY;
    Vec2_140FB8CD0(float x, float y) : fX(x), fY(y) {}
};

struct Source_140FB8CD0
{
    char unk0x00[0x08];
    unsigned int nScale;                    // 0x08
};

union Size_140FB8CD0
{
    struct
    {
        int nWidth;
        int nHeight;
    };
    unsigned char aBytes[8];
};

Size_140FB8CD0* sub_0000000140FBB6D0(Size_140FB8CD0* pSize);   // 0x0000000140FBB6D0

// Returns the size from sub_140FBB6D0 divided by the source's scale.
// 0x0000000140FB8CD0
Vec2_140FB8CD0 sub_0000000140FB8CD0(const Source_140FB8CD0* pSource)
{
    Size_140FB8CD0 tSize;
    sub_0000000140FBB6D0(&tSize);
    float fScale = 1.0f / (float)pSource->nScale;
    return Vec2_140FB8CD0((float)tSize.nWidth * fScale, (float)tSize.nHeight * fScale);
}
