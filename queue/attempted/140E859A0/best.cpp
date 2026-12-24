// Reads Euler angles (radians) for one element through 0x140E84A40, turns them into a unit quaternion (half-angle
// sines and cosines, x applied first) and stores it on the object through 0x140E84BD0. Returns the object.

float __cdecl sinf(float);
float __cdecl cosf(float);
#pragma intrinsic(sinf, cosf)

struct Vector3_140E859A0
{
    float x, y, z;

    Vector3_140E859A0() {}
    Vector3_140E859A0(const Vector3_140E859A0& tOther) : x(tOther.x), y(tOther.y), z(tOther.z) {}
};

struct Quat_140E85B40
{
    float x, y, z, w;

    Quat_140E85B40& sub_0000000140E85B40(Quat_140E85B40& tResult) const;   // 0x0000000140E85B40
};

Vector3_140E859A0 sub_0000000140E84A40(int nA, int nB, const void* pSource, bool bFlag);   // 0x0000000140E84A40

inline Quat_140E85B40 FromEuler_140E859A0(const Vector3_140E859A0& tAngles)
{
    const float fX = tAngles.x * 0.5f;
    const float fY = tAngles.y * 0.5f;
    const float fZ = tAngles.z * 0.5f;
    const float fSinX = sinf(fX);
    const float fCosX = cosf(fX);
    const float fSinY = sinf(fY);
    const float fCosY = cosf(fY);
    const float fSinZ = sinf(fZ);
    const float fCosZ = cosf(fZ);
    Quat_140E85B40 tQuat;
    tQuat.x = fCosZ * fCosY * fSinX - fSinZ * fSinY * fCosX;
    tQuat.y = fCosZ * fSinY * fCosX + fSinZ * fCosY * fSinX;
    tQuat.z = fSinZ * fCosY * fCosX - fCosZ * fSinY * fSinX;
    tQuat.w = fSinZ * fSinY * fSinX + fCosZ * fCosY * fCosX;
    return tQuat;
}

struct Target_140E859A0
{
    void sub_0000000140E84BD0(int nA, int nB, const Quat_140E85B40* pValue);   // 0x0000000140E84BD0
    Target_140E859A0* sub_0000000140E859A0(const void* pSource, int nIndex);
};

// 0x0000000140E859A0
Target_140E859A0* Target_140E859A0::sub_0000000140E859A0(const void* pSource, int nIndex)
{
    Quat_140E85B40 tQuat = FromEuler_140E859A0(sub_0000000140E84A40(nIndex, 0, pSource, false));
    Quat_140E85B40 tUnit;
    tQuat.sub_0000000140E85B40(tUnit);
    sub_0000000140E84BD0(0, nIndex, &tUnit);
    return this;
}
