// A dynamic initializer: assigns an empty bounding box (min at +FLT_MAX, max at -FLT_MAX) to its global and
// registers the global's destructor.

union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; };
union __declspec(intrin_type) __declspec(align(16)) __m128i { int m128i_i32[4]; };
extern "C" __m128i _mm_cvtsi32_si128(int nValue);
extern "C" __m128 _mm_castsi128_ps(__m128i tValue);
extern "C" float _mm_cvtss_f32(__m128 tValue);

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B46A0();   // 0x00000001415B46A0

struct Vec3_1400356B0
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08

    Vec3_1400356B0();   // 0x00000001403264A0
    Vec3_1400356B0(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};
// iblis: differs the corner constructor is the shared do-nothing function at 0x1403264A0 (returns its argument)

struct Box_1400356B0
{
    Vec3_1400356B0 aCorner[2];              // 0x00

    // Empties the box: min at +FLT_MAX and max at -FLT_MAX, so the first point added sets both.
    Box_1400356B0()
    {
        float fMax = _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(0x7F7FFFFF)));
        aCorner[0] = Vec3_1400356B0(fMax, fMax, fMax);
        float fMin = _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(0xFF7FFFFF)));
        aCorner[1] = Vec3_1400356B0(fMin, fMin, fMin);
    }
};
__declspec(align(16))
extern Box_1400356B0 g_0000000141F96560;   // 0x0000000141F96560
// iblis: differs other units see this global as Block_14093C0B0 (six floats); its initializer builds it as two corner vectors

// 0x00000001400356B0
void sub_00000001400356B0()
{
    g_0000000141F96560 = Box_1400356B0();
    atexit(sub_00000001415B46A0);
}
