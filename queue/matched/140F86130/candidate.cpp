// Copies the local matrix into both world matrices, then scales the first three rows of the second one by the
// object's x, y and z scale. Always true.
union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; };
extern "C" __m128 _mm_load_ss(const float* pSource);
extern "C" __m128 _mm_shuffle_ps(__m128 a, __m128 b, unsigned int nMask);
extern "C" __m128 _mm_mul_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_loadu_ps(const float* pSource);
extern "C" void _mm_storeu_ps(float* pDest, __m128 tValue);
#pragma intrinsic(_mm_load_ss, _mm_shuffle_ps, _mm_mul_ps, _mm_loadu_ps, _mm_storeu_ps)

struct Row_140F86130
{
    float aValues[4];
};

struct Matrix_140F86130
{
    Row_140F86130 aRows[4];
};

struct Object_140F86130
{
    char _unk0x000[0x158];
    Matrix_140F86130 tLocal;                // 0x158
    char _unk0x198[0x2C];
    float fScaleX;                          // 0x1C4
    float fScaleY;                          // 0x1C8
    float fScaleZ;                          // 0x1CC
    char _unk0x1D0[8];
    Matrix_140F86130 tScaled;               // 0x1D8
    Matrix_140F86130 tWorld;                // 0x218

    bool Update();
};

// Multiplies one row by a scale in place.
inline void ScaleRow_140F86130(Row_140F86130& tRow, const float& fScale)
{
    __m128 tScale = _mm_load_ss(&fScale);
    tScale = _mm_shuffle_ps(tScale, tScale, 0);
    _mm_storeu_ps(tRow.aValues, _mm_mul_ps(tScale, _mm_loadu_ps(tRow.aValues)));
}

// 0x0000000140F86130
bool Object_140F86130::Update()
{
    tWorld = tLocal;
    tScaled = tLocal;
    ScaleRow_140F86130(tScaled.aRows[0], fScaleX);
    ScaleRow_140F86130(tScaled.aRows[1], fScaleY);
    ScaleRow_140F86130(tScaled.aRows[2], fScaleZ);
    return true;
}
