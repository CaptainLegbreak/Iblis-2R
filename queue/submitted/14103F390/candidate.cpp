struct Vec3_14103F390
{
    float fX;
    float fY;
    float fZ;
    Vec3_14103F390(float x, float y, float z) : fX(x), fY(y), fZ(z) {}
};

struct Source_14103F390
{
    char unk0x00[0x08];
    unsigned int nScale;                    // 0x08
};

union Size_14103F390
{
    struct
    {
        float fWidth;
        float fHeight;
        float fDepth;
    };
    unsigned char aBytes[12];
};

Size_14103F390* sub_000000014103FF20(Size_14103F390* pSize);   // 0x000000014103FF20
// iblis: differs the result is taken through its address, which the caller passes either way

// Returns the size from sub_14103FF20 divided by the source's scale.
// The source, held by reference and passed by value.
struct Ref_14103F390
{
    const Source_14103F390* p;
};

// 0x000000014103F390
Vec3_14103F390 sub_000000014103F390(Ref_14103F390 tRef)
{
    Size_14103F390 tSize;
    sub_000000014103FF20(&tSize);
    float f_ = 1.0f / (float)tRef.p->nScale;
    float& f = f_;
    Vec3_14103F390 t(0, 0, 0);
    t.fX = tSize.fWidth * f;
    t.fY = tSize.fHeight * f;
    t.fZ = tSize.fDepth * f;
    return t;
}
