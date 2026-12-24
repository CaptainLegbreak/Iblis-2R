struct Vec4_14058AC70
{
    float x, y, z, w;
};

struct Object_14058AC70
{
    char pad_0000[0x28];            // 0x00
    Vec4_14058AC70 vColor;          // 0x28
    float fA;                       // 0x38
    float fB;                       // 0x3C
    long long nC;                   // 0x40
    long long nD;                   // 0x48
};

extern const Vec4_14058AC70 g_00000001417365C0;   // 0x00000001417365C0
extern float g_00000001418A35B4;   // 0x00000001418A35B4

// 0x000000014058AC70
void sub_000000014058AC70(Object_14058AC70* pObject)
{
    pObject->vColor = g_00000001417365C0;
    pObject->fA = 0.0f;
    pObject->fB = g_00000001418A35B4;
    pObject->nC = 0;
    pObject->nD = 0;
}
