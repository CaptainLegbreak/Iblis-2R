struct Vec3 { double x, y, z; };
struct __declspec(align(16)) AlignedVec3 { Vec3 v; };
extern const AlignedVec3 g_0000000142621B70;   // 0x0000000142621B70

struct Source_1410651F0
{
    char _unk0x00[0x188];
    Vec3 vPosition;                         // 0x188
};

struct Object_1410651F0
{
    char _unk0x00[0x60];
    char aTransform[0x10];                  // 0x60
    Source_1410651F0* pSource;              // 0x70
};

struct Vector3;
struct Box_141066890
{
    Box_141066890& Scale(const Vector3& tScale);   // 0x0000000141066890
};

// Writes the source's position at +0x188 run through the transform at +0x60, or the default vector when there is no
// source.
// 0x00000001410651F0
void sub_00000001410651F0(Object_1410651F0* pObject, Vec3* pResult)
{
    Source_1410651F0* pSource = pObject->pSource;
    if (pSource)
    {
        Vec3 vPosition = pSource->vPosition;
        ((Box_141066890*)(&vPosition))->Scale(*(const Vector3*)pObject->aTransform);
        *pResult = vPosition;
    }
    else
    {
        *pResult = g_0000000142621B70.v;
    }
}
