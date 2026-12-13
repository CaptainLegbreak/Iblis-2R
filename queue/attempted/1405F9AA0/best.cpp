struct Vec4_1405F9AA0
{
    float x, y, z, w;
};

struct Object_1405F9AA0
{
    char pad_0000[0x28];            // 0x00
    Vec4_1405F9AA0 vColor;          // 0x28
    float fA;                       // 0x38
    float fB;                       // 0x3C
    long long nC;                   // 0x40
    long long nD;                   // 0x48
};

extern const Vec4_1405F9AA0 g_0000000141823280;   // 0x0000000141823280
extern float g_0000000141992594;   // 0x0000000141992594

// 0x00000001405F9AA0
void sub_00000001405F9AA0(Object_1405F9AA0* pObject)
{
    pObject->vColor = g_0000000141823280;
    pObject->fA = 0.0f;
    pObject->fB = g_0000000141992594;
    pObject->nC = 0;
    pObject->nD = 0;
}
