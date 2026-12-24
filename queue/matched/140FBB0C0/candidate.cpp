struct Vec3_140FBB0C0
{
    float fX;
    float fY;
    float fZ;
    Vec3_140FBB0C0(float x, float y, float z) : fX(x), fY(y), fZ(z) {}
};

struct Source_140FBB0C0
{
    char unk0x00[0x08];
    unsigned int nScale;                    // 0x08
};

union Size_140FBB0C0
{
    struct
    {
        float fWidth;
        float fHeight;
        float fDepth;
    };
    unsigned char aBytes[12];
};

Size_140FBB0C0* sub_0000000140FBBC50(Size_140FBB0C0* pSize);   // 0x0000000140FBBC50
// iblis: differs the result is taken through its address, which the caller passes either way

// Returns the size from sub_140FBBC50 divided by the source's scale.
// The source, held by reference and passed by value.
struct Ref_140FBB0C0
{
    const Source_140FBB0C0* p;
};

// 0x0000000140FBB0C0
Vec3_140FBB0C0 sub_0000000140FBB0C0(Ref_140FBB0C0 tRef)
{
    Size_140FBB0C0 tSize;
    sub_0000000140FBBC50(&tSize);
    float f_ = 1.0f / (float)tRef.p->nScale;
    float& f = f_;
    Vec3_140FBB0C0 t(0, 0, 0);
    t.fX = tSize.fWidth * f;
    t.fY = tSize.fHeight * f;
    t.fZ = tSize.fDepth * f;
    return t;
}
