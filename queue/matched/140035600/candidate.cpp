// A dynamic initializer: assigns an empty bounding box (min at +FLT_MAX, max at -FLT_MAX) to its global and
// registers the global's destructor.

union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; };
union __declspec(intrin_type) __declspec(align(16)) __m128i { int m128i_i32[4]; };
extern "C" __m128i _mm_cvtsi32_si128(int nValue);
extern "C" __m128 _mm_castsi128_ps(__m128i tValue);
extern "C" float _mm_cvtss_f32(__m128 tValue);

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141525F20();   // 0x0000000141525F20

struct Vec3_140035600
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08

    Vec3_140035600();   // 0x00000001402DCFB0
    Vec3_140035600(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};
// iblis: differs the corner constructor is the shared do-nothing function at 0x1402DCFB0 (returns its argument)

struct Box_140035600
{
    Vec3_140035600 aCorner[2];              // 0x00

    // Empties the box: min at +FLT_MAX and max at -FLT_MAX, so the first point added sets both.
    Box_140035600()
    {
        float fMax = _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(0x7F7FFFFF)));
        aCorner[0] = Vec3_140035600(fMax, fMax, fMax);
        float fMin = _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(0xFF7FFFFF)));
        aCorner[1] = Vec3_140035600(fMin, fMin, fMin);
    }
};
__declspec(align(16))
extern Box_140035600 g_0000000141EA7150;   // 0x0000000141EA7150
// iblis: differs other units see this global as Block_1408CA840 (six floats); its initializer builds it as two corner vectors

// 0x0000000140035600
void sub_0000000140035600()
{
    g_0000000141EA7150 = Box_140035600();
    atexit(sub_0000000141525F20);
}
