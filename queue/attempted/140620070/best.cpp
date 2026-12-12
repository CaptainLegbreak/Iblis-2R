union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
extern "C" void _mm_storeu_ps(float* pValues, __m128 vValue);
struct Obj { char pad[0x60]; float m[12]; };

// 0x0000000140620070
void sub_0000000140620070(Obj* o, const __m128* s)
{
    _mm_storeu_ps(o->m + 0, s[0]);
    _mm_storeu_ps(o->m + 4, s[1]);
    _mm_storeu_ps(o->m + 8, s[2]);
}
