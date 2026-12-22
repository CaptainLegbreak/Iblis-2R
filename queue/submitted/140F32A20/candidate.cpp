union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};

extern "C" __m128 _mm_loadu_ps(const float* pValues);
extern "C" void _mm_storeu_ps(float* pValues, __m128 vValue);
extern "C" __m128 _mm_mul_ps(__m128 vLeft, __m128 vRight);
extern "C" __m128 _mm_add_ps(__m128 vLeft, __m128 vRight);

struct D2Vector4Strc
{
    float f[4];

    D2Vector4Strc() {}
    D2Vector4Strc(__m128 v) { _mm_storeu_ps(f, v); }
    __m128 Load() const { return _mm_loadu_ps(f); }

    D2Vector4Strc operator*(const D2Vector4Strc& tOther) const { return D2Vector4Strc(_mm_mul_ps(Load(), tOther.Load())); }
    D2Vector4Strc operator+(const D2Vector4Strc& tOther) const { return D2Vector4Strc(_mm_add_ps(Load(), tOther.Load())); }

    D2Vector4Strc MultiplyAdd(const D2Vector4Strc& tScale, const D2Vector4Strc& tOffset) const;
};

// 0x0000000140F32A20
D2Vector4Strc D2Vector4Strc::MultiplyAdd(const D2Vector4Strc& tScale, const D2Vector4Strc& tOffset) const
{
    D2Vector4Strc vThis = *this;
    return vThis * tScale + tOffset;
}
