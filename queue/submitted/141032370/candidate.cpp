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
Quaternion_141032370* sub_000000014102A540(Quaternion_141032370* pOut);   // 0x000000014102A540
struct Object_141032370;
void sub_0000000141033270(Object_141032370* pThis, int nHandle);   // 0x0000000141033270

struct Object_141032370
{
    char unk0x00[0x08];
    Quaternion_141032370 tSum;              // 0x08
    Quaternion_141032370 tResult;           // 0x18
    float fWeight;                          // 0x28
    int nLocks;                             // 0x2C
    char unk0x30[0x68 - 0x30];
    int nPending;                           // 0x68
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

// Turns the weighted sum of rotations into the result, or uses the identity when nothing was added.
// 0x0000000141032370
void sub_0000000141032370(Object_141032370* pThis)
{
    if (pThis->nPending)
    {
        sub_0000000141033270(pThis, pThis->nPending);
        pThis->nPending = 0;
    }
    if (pThis->fWeight != 0.0f)
    {
        const float fScale = 1.0f / pThis->fWeight;
        pThis->tResult = pThis->tSum * fScale;
    }
    else
    {
        Quaternion_141032370 tIdentity;
        pThis->tResult = *sub_000000014102A540(&tIdentity);
        if (!pThis->nLocks)
            pThis->tSum = *sub_000000014102A540(&tIdentity);
    }
}
