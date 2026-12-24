#include <xmmintrin.h>
// iblis: fp:fast
struct Quaternion_140FAE0A0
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
Quaternion_140FAE0A0* sub_0000000140FA6270(Quaternion_140FAE0A0* pOut);   // 0x0000000140FA6270
struct Object_140FAE0A0;
void sub_0000000140FAEFA0(Object_140FAE0A0* pThis, int nHandle);   // 0x0000000140FAEFA0

struct Object_140FAE0A0
{
    char unk0x00[0x08];
    Quaternion_140FAE0A0 tSum;              // 0x08
    Quaternion_140FAE0A0 tResult;           // 0x18
    float fWeight;                          // 0x28
    int nLocks;                             // 0x2C
    char unk0x30[0x68 - 0x30];
    int nPending;                           // 0x68
};

inline Quaternion_140FAE0A0 operator*(const Quaternion_140FAE0A0& q, float f)
{
    Quaternion_140FAE0A0 r;
    r.x = q.x * f;
    r.y = q.y * f;
    r.z = q.z * f;
    r.w = q.w * f;
    return r;
}

// Turns the weighted sum of rotations into the result, or uses the identity when nothing was added.
// 0x0000000140FAE0A0
void sub_0000000140FAE0A0(Object_140FAE0A0* pThis)
{
    if (pThis->nPending)
    {
        sub_0000000140FAEFA0(pThis, pThis->nPending);
        pThis->nPending = 0;
    }
    if (pThis->fWeight != 0.0f)
    {
        const float fScale = 1.0f / pThis->fWeight;
        pThis->tResult = pThis->tSum * fScale;
    }
    else
    {
        Quaternion_140FAE0A0 tIdentity;
        pThis->tResult = *sub_0000000140FA6270(&tIdentity);
        if (!pThis->nLocks)
            pThis->tSum = *sub_0000000140FA6270(&tIdentity);
    }
}
