
struct Source_140FBB150
{
    char unk0x00[0x08];
    unsigned int nScale;                    // 0x08
};

struct Size_140FBB150
{
    float a[4];

    Size_140FBB150() {}
};

Size_140FBB150* sub_0000000140FBBD60(Size_140FBB150* pSize);   // 0x0000000140FBBD60
// iblis: differs the result is taken through its address, which the caller passes either way

// The source, held by reference and passed by value.
struct Ref_140FBB150
{
    const Source_140FBB150* p;
};

// Returns the four components from sub_140FBBD60 divided by the source's scale.
// 0x0000000140FBB150
Size_140FBB150 sub_0000000140FBB150(Ref_140FBB150 tSource)
{
    Size_140FBB150 tSize;
    sub_0000000140FBBD60(&tSize);
    float f = 1.0f / (float)tSource.p->nScale;
    Size_140FBB150 tResult;
    for (int i = 0; i < 4; ++i)
        tResult.a[i] = tSize.a[i] * f;
    return tResult;
}
