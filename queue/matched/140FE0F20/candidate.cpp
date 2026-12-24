struct Vec3 { double x, y, z; };
struct __declspec(align(16)) AlignedVec3 { Vec3 v; };
extern const AlignedVec3 g_0000000142532010;   // 0x0000000142532010

struct Source_140FE0F20
{
    char _unk0x00[0x188];
    Vec3 vPosition;                         // 0x188
};

struct Object_140FE0F20
{
    char _unk0x00[0x60];
    char aTransform[0x10];                  // 0x60
    Source_140FE0F20* pSource;              // 0x70
};

struct Vector3;
struct Box_140FE25C0
{
    Box_140FE25C0& Scale(const Vector3& tScale);   // 0x0000000140FE25C0
};

// Writes the source's position at +0x188 run through the transform at +0x60, or the default vector when there is no
// source.
// 0x0000000140FE0F20
void sub_0000000140FE0F20(Object_140FE0F20* pObject, Vec3* pResult)
{
    Source_140FE0F20* pSource = pObject->pSource;
    if (pSource)
    {
        Vec3 vPosition = pSource->vPosition;
        ((Box_140FE25C0*)(&vPosition))->Scale(*(const Vector3*)pObject->aTransform);
        *pResult = vPosition;
    }
    else
    {
        *pResult = g_0000000142532010.v;
    }
}
