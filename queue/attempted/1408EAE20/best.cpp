#include <xmmintrin.h>
#include <math.h>

struct Angles_1408EAE20
{
    float fPitch;
    float fYaw;
    float fRoll;
};

struct alignas(16) Vector_1408EAE20
{
    __m128 v;
};

struct Quat_1408EAE20
{
    float x;
    float y;
    float z;
    float w;
};

struct Transform_1408EAE20;

Vector_1408EAE20* sub_00000001404BA290(Vector_1408EAE20* pResult, const Angles_1408EAE20* pAngles);   // 0x00000001404BA290
Transform_1408EAE20* sub_0000000140B51B50(Transform_1408EAE20* pResult, const Vector_1408EAE20* pScale, const Quat_1408EAE20* pRotation, const Vector_1408EAE20* pTranslation);   // 0x0000000140B51B50
extern const Vector_1408EAE20 g_0000000141575290;   // 0x0000000141575290
extern const Vector_1408EAE20 g_0000000141575310;   // 0x0000000141575310

struct Object_1408EAE20
{
    char aPad00[0x20];
    __m128 vDirection;                      // 0x20
};

// Builds a transform that faces the object's direction: yaw from atan2(x, z), the given pitch, no roll.
// 0x00000001408EAE20
Transform_1408EAE20* sub_00000001408EAE20(Transform_1408EAE20* pResult, const Object_1408EAE20* pObject, float fPitch)
{
    __m128 vDirection = pObject->vDirection;
    Vector_1408EAE20 tRotation;
    const Vector_1408EAE20* pRotation;
    {
        Angles_1408EAE20 tAngles;
        tAngles.fPitch = fPitch;
        tAngles.fYaw = atan2f(vDirection.m128_f32[0], vDirection.m128_f32[2]);
        tAngles.fRoll = 0.0f;
        pRotation = sub_00000001404BA290(&tRotation, &tAngles);
    }
    {
        Vector_1408EAE20 tTranslation;
        tTranslation.v = g_0000000141575290.v;
        Quat_1408EAE20 tQuat;
        __m128 v = pRotation->v;
        tQuat.x = v.m128_f32[0];
        tQuat.y = v.m128_f32[1];
        Vector_1408EAE20 tScale;
        tScale.v = g_0000000141575310.v;
        tQuat.z = v.m128_f32[2];
        tQuat.w = v.m128_f32[3];
        sub_0000000140B51B50(pResult, &tScale, &tQuat, &tTranslation);
    }
    return pResult;
}
