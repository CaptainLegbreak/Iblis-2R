struct Vec3_14103D020
{
    float fX;
    float fY;
    float fZ;
    Vec3_14103D020(float x, float y, float z) : fX(x), fY(y), fZ(z) {}
};

struct Source_14103D020
{
    char unk0x00[0x08];
    unsigned int nScale;                    // 0x08
};

struct Size_14103D020
{
    int nWidth;                             // 0x00
    int nHeight;                            // 0x04
    int nDepth;                             // 0x08
};

Size_14103D020* sub_000000014103FAD0(Size_14103D020* pSize);   // 0x000000014103FAD0
// iblis: differs the result is taken through its address, which the caller passes either way

// Returns the size from sub_14103FAD0 divided by the source's scale.
// The source, held by reference and passed by value.
struct Ref_14103D020
{
    const Source_14103D020* p;
};

// 0x000000014103D020
Vec3_14103D020 sub_000000014103D020(Ref_14103D020 tRef)
{
    Size_14103D020 tSize;
    sub_000000014103FAD0(&tSize);
    float f_ = 1.0f / (float)tRef.p->nScale;
    float& f = f_;
    Vec3_14103D020 t(0, 0, 0);
    t.fX = (float)tSize.nWidth * f;
    t.fY = (float)tSize.nHeight * f;
    t.fZ = (float)tSize.nDepth * f;
    return t;
}
