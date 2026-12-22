
struct Source_14103F420
{
    char unk0x00[0x08];
    unsigned int nScale;                    // 0x08
};

struct Size_14103F420
{
    float a[4];

    Size_14103F420() {}
};

Size_14103F420* sub_0000000141040030(Size_14103F420* pSize);   // 0x0000000141040030
// iblis: differs the result is taken through its address, which the caller passes either way

// The source, held by reference and passed by value.
struct Ref_14103F420
{
    const Source_14103F420* p;
};

// Returns the four components from sub_141040030 divided by the source's scale.
// 0x000000014103F420
Size_14103F420 sub_000000014103F420(Ref_14103F420 tSource)
{
    Size_14103F420 tSize;
    sub_0000000141040030(&tSize);
    float f = 1.0f / (float)tSource.p->nScale;
    Size_14103F420 tResult;
    for (int i = 0; i < 4; ++i)
        tResult.a[i] = tSize.a[i] * f;
    return tResult;
}
