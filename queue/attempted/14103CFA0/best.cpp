struct Vec2_14103CFA0
{
    float fX;
    float fY;
    Vec2_14103CFA0(float x, float y) : fX(x), fY(y) {}
};

struct Source_14103CFA0
{
    char unk0x00[0x08];
    unsigned int nScale;                    // 0x08
};

union Size_14103CFA0
{
    struct
    {
        int nWidth;
        int nHeight;
    };
    unsigned char aBytes[8];
};

Size_14103CFA0* sub_000000014103F9A0(Size_14103CFA0* pSize);   // 0x000000014103F9A0

// Returns the size from sub_14103F9A0 divided by the source's scale.
// 0x000000014103CFA0
Vec2_14103CFA0 sub_000000014103CFA0(const Source_14103CFA0* pSource)
{
    Size_14103CFA0 tSize;
    sub_000000014103F9A0(&tSize);
    float fScale = 1.0f / (float)pSource->nScale;
    return Vec2_14103CFA0((float)tSize.nWidth * fScale, (float)tSize.nHeight * fScale);
}
