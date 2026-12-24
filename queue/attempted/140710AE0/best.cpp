union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
extern "C" __m128 _mm_mul_ps(__m128 a, __m128 b);

extern const __m128 g_00000001415781A0;   // 0x00000001415781A0

static __forceinline __m128 MakeVector_140710AE0(float x, float y, float z, float w)
{
    __m128 v;
    v.m128_f32[0] = x;
    v.m128_f32[1] = y;
    v.m128_f32[2] = z;
    v.m128_f32[3] = w;
    return v;
}

struct Box_140710AE0
{
    __m128 vMin;                            // 0x00
    __m128 vMax;                            // 0x10

    __forceinline void Scale(const __m128& vScale)
    {
        vMin = _mm_mul_ps(vMin, vScale);
        vMax = _mm_mul_ps(vMax, vScale);
    }
};

struct Extents_140710AE0
{
    float aMin[3];                          // 0x00
    float aMax[3];                          // 0x0C
};

struct Shape_140710AE0
{
    __m128 vScale;                          // 0x00
    char pad10[0x10];
    const Extents_140710AE0* pExtents;      // 0x20

    Box_140710AE0* GetBounds(Box_140710AE0* pBox) const;
};

// The shape's bounding box scaled by its scale; the default box when it has no extents.
// 0x0000000140710AE0
Box_140710AE0* Shape_140710AE0::GetBounds(Box_140710AE0* pBox) const
{
    if (!pExtents)
    {
        const __m128 vDefault = g_00000001415781A0;
        pBox->vMin = vDefault;
        pBox->vMax = vDefault;
    }
    else
    {
        pBox->vMin = MakeVector_140710AE0(pExtents->aMin[0], pExtents->aMin[1], pExtents->aMin[2], 0.0f);
        pBox->vMax = MakeVector_140710AE0(pExtents->aMax[0], pExtents->aMax[1], pExtents->aMax[2], 0.0f);
    }
    pBox->Scale(vScale);
    return pBox;
}
