#include <xmmintrin.h>
#include <math.h>

struct Angles_14095DAF0
{
    float fPitch;
    float fYaw;
    float fRoll;
};

struct alignas(16) Vector_14095DAF0
{
    __m128 v;
};

struct Quat_14095DAF0
{
    float x;
    float y;
    float z;
    float w;
};

struct Transform_14095DAF0;

Vector_14095DAF0* sub_0000000140528B70(Vector_14095DAF0* pResult, const Angles_14095DAF0* pAngles);   // 0x0000000140528B70
Transform_14095DAF0* sub_0000000140BCBEF0(Transform_14095DAF0* pResult, const Vector_14095DAF0* pScale, const Quat_14095DAF0* pRotation, const Vector_14095DAF0* pTranslation);   // 0x0000000140BCBEF0
extern const Vector_14095DAF0 g_0000000141651030;   // 0x0000000141651030
extern const Vector_14095DAF0 g_00000001416530B0;   // 0x00000001416530B0

struct Object_14095DAF0
{
    char aPad00[0x20];
    __m128 vDirection;                      // 0x20
};

// Builds a transform that faces the object's direction: yaw from atan2(x, z), the given pitch, no roll.
// 0x000000014095DAF0
Transform_14095DAF0* sub_000000014095DAF0(Transform_14095DAF0* pResult, const Object_14095DAF0* pObject, float fPitch)
{
    __m128 vDirection = pObject->vDirection;
    Vector_14095DAF0 tRotation;
    const Vector_14095DAF0* pRotation;
    {
        Angles_14095DAF0 tAngles;
        tAngles.fPitch = fPitch;
        tAngles.fYaw = atan2f(vDirection.m128_f32[0], vDirection.m128_f32[2]);
        tAngles.fRoll = 0.0f;
        pRotation = sub_0000000140528B70(&tRotation, &tAngles);
    }
    {
        Vector_14095DAF0 tTranslation;
        tTranslation.v = g_0000000141651030.v;
        Quat_14095DAF0 tQuat;
        __m128 v = pRotation->v;
        tQuat.x = v.m128_f32[0];
        tQuat.y = v.m128_f32[1];
        Vector_14095DAF0 tScale;
        tScale.v = g_00000001416530B0.v;
        tQuat.z = v.m128_f32[2];
        tQuat.w = v.m128_f32[3];
        sub_0000000140BCBEF0(pResult, &tScale, &tQuat, &tTranslation);
    }
    return pResult;
}
