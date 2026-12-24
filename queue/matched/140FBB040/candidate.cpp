struct Vec2_140FBB040
{
    float fX;
    float fY;
    Vec2_140FBB040(float x, float y) : fX(x), fY(y) {}
};

struct Source_140FBB040
{
    char unk0x00[0x08];
    unsigned int nScale;                    // 0x08
};

union Size_140FBB040
{
    struct
    {
        float fWidth;
        float fHeight;
    };
    unsigned char aBytes[8];
};

Size_140FBB040* sub_0000000140FBBB50(Size_140FBB040* pSize);   // 0x0000000140FBBB50
// iblis: differs the result is taken through its address, which the caller passes either way

// Returns the size from sub_140FBBB50 divided by the source's scale.
// 0x0000000140FBB040
Vec2_140FBB040 sub_0000000140FBB040(const Source_140FBB040* pSource)
{
    Size_140FBB040 tSize;
    sub_0000000140FBBB50(&tSize);
    float f_ = 1.0f / (float)pSource->nScale; float& f = f_; return Vec2_140FBB040(tSize.fWidth * f, tSize.fHeight * f);
}
