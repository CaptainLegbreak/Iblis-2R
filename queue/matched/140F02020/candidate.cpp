#include <xmmintrin.h>
struct Vector4_140F02020
{
    float x, y, z, w;
};
struct Matrix_140F02020
{
    Vector4_140F02020 aRows[4];
};
struct Transform_140FCA4B0
{
    virtual bool Update(void* pState);      // 0x00
    char aUnknown08[0x10];                  // 0x08
    Matrix_140F02020 tMatrix;                // 0x18
    char aUnknown58[0x24];                  // 0x58

    bool SetAngles();                       // 0x0000000140FCA4B0
    __forceinline void Refresh() { Update(&tMatrix); SetAngles(); }
};
struct Object_140F02020
{
    char aUnknown00[0x12C];
    bool bReady;                            // 0x12C
    char aUnknown12D[0x140 - 0x12D];
    Transform_140FCA4B0 tTransform;         // 0x140
    float aUnknown1C0;                      // 0x1C0
    float fScaleX;                          // 0x1C4
    float fScaleY;                          // 0x1C8
    float fScaleZ;                          // 0x1CC
    char aUnknown1D0[8];
    Matrix_140F02020 tScaled;                // 0x1D8
    Matrix_140F02020 tUnscaled;              // 0x218

    bool sub_0000000140F02020();
};
void sub_0000000140F01740(Object_140F02020* pObject);   // 0x0000000140F01740
// iblis: differs the object is in rcx here as in the callee; the other unit only passes the address on
inline void Scale_140F02020(Vector4_140F02020& v, float f)
{
    const __m128 r = _mm_loadu_ps(&v.x);
    __m128 s = _mm_load_ss(&f);
    s = _mm_shuffle_ps(s, s, 0);
    _mm_storeu_ps(&v.x, _mm_mul_ps(s, r));
}

// Loads the object, works out its transform and keeps the matrix twice: as it is and with the axes scaled.
// 0x0000000140F02020
bool Object_140F02020::sub_0000000140F02020()
{
    sub_0000000140F01740(this);
    tTransform.Refresh();
    tUnscaled = tTransform.tMatrix;
    tScaled = tTransform.tMatrix;
    Scale_140F02020(tScaled.aRows[0], fScaleX);
    Scale_140F02020(tScaled.aRows[1], fScaleY);
    Scale_140F02020(tScaled.aRows[2], fScaleZ);
    bReady = true;
    return true;
}
