extern "C" double fabs(double);
#pragma intrinsic(fabs)

struct Vector3
{
    float fX;   // 0x00
    float fY;   // 0x04
    float fZ;   // 0x08
};

struct Quaternion_14104E780
{
    float a[4];
};

namespace
{
// 0x00000001400C7050
__declspec(noinline) float sub_00000001400C7050(float f)
{
    return (float)fabs(f);
}
}

Vector3* sub_0000000140FEC1B0(Vector3* pOut, const Vector3* pDegrees);   // 0x0000000140FEC1B0
Quaternion_14104E780* sub_0000000140FEC320(Quaternion_14104E780* pOut, const Vector3* pRadians);   // 0x0000000140FEC320

inline float Snap_14104E780(float f)
{
    return sub_00000001400C7050(f) >= 1e-08f ? f : 0.0f;
}

struct Transform_14104E780
{
    virtual bool Update(void* pState);              // 0x00
    Quaternion_14104E780 tRotation;                 // 0x08
    char aState[0x64 - 0x18];                       // 0x18
    Vector3 tAngles;                                // 0x64

    bool SetAngles();
};

// Snaps near-zero angles to zero, turns the angles (degrees) into a rotation and updates.
// 0x000000014104E780
bool Transform_14104E780::SetAngles()
{
    tAngles.fX = Snap_14104E780(tAngles.fX);
    tAngles.fY = Snap_14104E780(tAngles.fY);
    float fZ = tAngles.fZ;
    float fSnapped = 0.0f;
    if (sub_00000001400C7050(fZ) >= 1e-08f)
        fSnapped = fZ;
    tAngles.fZ = fSnapped;
    struct Work { Quaternion_14104E780 tRotationOut; Vector3 tRadians; } t;   // the two temporaries, in the original's stack order
    sub_0000000140FEC1B0(&t.tRadians, &tAngles);
    tRotation = *sub_0000000140FEC320(&t.tRotationOut, &t.tRadians);
    Update(aState);
    return true;
}
