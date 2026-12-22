struct Vec2_14103F310
{
    float fX;
    float fY;
    Vec2_14103F310(float x, float y) : fX(x), fY(y) {}
};

struct Source_14103F310
{
    char unk0x00[0x08];
    unsigned int nScale;                    // 0x08
};

union Size_14103F310
{
    struct
    {
        float fWidth;
        float fHeight;
    };
    unsigned char aBytes[8];
};

Size_14103F310* sub_000000014103FE20(Size_14103F310* pSize);   // 0x000000014103FE20
// iblis: differs the result is taken through its address, which the caller passes either way

// Returns the size from sub_14103FE20 divided by the source's scale.
// 0x000000014103F310
Vec2_14103F310 sub_000000014103F310(const Source_14103F310* pSource)
{
    Size_14103F310 tSize;
    sub_000000014103FE20(&tSize);
    float f_ = 1.0f / (float)pSource->nScale; float& f = f_; return Vec2_14103F310(tSize.fWidth * f, tSize.fHeight * f);
}
