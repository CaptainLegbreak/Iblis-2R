struct Vec3_140FB8D50
{
    float fX;
    float fY;
    float fZ;
    Vec3_140FB8D50(float x, float y, float z) : fX(x), fY(y), fZ(z) {}
};

struct Source_140FB8D50
{
    char unk0x00[0x08];
    unsigned int nScale;                    // 0x08
};

struct Size_140FB8D50
{
    int nWidth;                             // 0x00
    int nHeight;                            // 0x04
    int nDepth;                             // 0x08
};

Size_140FB8D50* sub_0000000140FBB800(Size_140FB8D50* pSize);   // 0x0000000140FBB800
// iblis: differs the result is taken through its address, which the caller passes either way

// Returns the size from sub_140FBB800 divided by the source's scale.
// The source, held by reference and passed by value.
struct Ref_140FB8D50
{
    const Source_140FB8D50* p;
};

// 0x0000000140FB8D50
Vec3_140FB8D50 sub_0000000140FB8D50(Ref_140FB8D50 tRef)
{
    Size_140FB8D50 tSize;
    sub_0000000140FBB800(&tSize);
    float f_ = 1.0f / (float)tRef.p->nScale;
    float& f = f_;
    Vec3_140FB8D50 t(0, 0, 0);
    t.fX = (float)tSize.nWidth * f;
    t.fY = (float)tSize.nHeight * f;
    t.fZ = (float)tSize.nDepth * f;
    return t;
}
