#include <xmmintrin.h>
// iblis: fp:fast
struct Quaternion_141032370
{
    union
    {
        struct
        {
            float x;
            float y;
            float z;
            float w;
        };
        float a[4];
    };

};
extern float g_0000000142068548;   // 0x0000000142068548
// 0x000000014102A540
static __declspec(noinline) Quaternion_141032370* sub_000000014102A540(Quaternion_141032370* pOut)
{
    Quaternion_141032370 t;
    _mm_storeu_ps(t.a, _mm_set1_ps(g_0000000142068548));
    *pOut = t;
    return pOut;
}
struct Object_141032740
{
    char aPad00[0x04];
    Quaternion_141032370 tSum;              // 0x04
    Quaternion_141032370 tResult;           // 0x14
    float fWeight;                          // 0x24
};

inline Quaternion_141032370 operator*(const Quaternion_141032370& q, float f)
{
    Quaternion_141032370 r;
    r.x = q.x * f;
    r.y = q.y * f;
    r.z = q.z * f;
    r.w = q.w * f;
    return r;
}

// Turns the weighted sum of rotations into the result, or resets both to the identity when nothing was added.
// 0x0000000141032740
void sub_0000000141032740(Object_141032740* pThis)
{
    if (pThis->fWeight != 0.0f)
    {
        const float fScale = 1.0f / pThis->fWeight;
        pThis->tResult = pThis->tSum * fScale;
    }
    else
    {
        Quaternion_141032370 aIdentity[1];
        Quaternion_141032370& tIdentity = aIdentity[0];
        pThis->tResult = *sub_000000014102A540(&tIdentity);
        pThis->tSum = *sub_000000014102A540(&tIdentity);
    }
}
