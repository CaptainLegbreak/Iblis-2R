// Quaternion from Euler angles: one rotation about each axis from half the angle, combined x, then y, then z.

extern "C" float __cdecl sinf(float x);
extern "C" float __cdecl cosf(float x);

struct Quat_1404BA150
{
    float x;   // 0x00
    float y;   // 0x04
    float z;   // 0x08
    float w;   // 0x0C
};

struct Vec3_1404BA290
{
    float x, y, z;
};

Quat_1404BA150 sub_00000001404BA150(const Quat_1404BA150& a, const Quat_1404BA150& b); // 0x00000001404BA150

// The quaternion product above, which LTCG inlined for the first pair.
__forceinline Quat_1404BA150 Mul_1404BA290(const Quat_1404BA150& a, const Quat_1404BA150& b)
{
    Quat_1404BA150 r;
    r.x = b.x * a.w + a.x * b.w + b.z * a.y - b.y * a.z;
    r.y = b.y * a.w - b.z * a.x + a.y * b.w + a.z * b.x;
    r.z = b.z * a.w + b.y * a.x - a.y * b.x + a.z * b.w;
    r.w = a.w * b.w - b.x * a.x - b.y * a.y - a.z * b.z;
    return r;
}

__forceinline Quat_1404BA150 AxisAngle_1404BA290(float ax, float ay, float az, float fAngle)
{
    float fHalf = fAngle * 0.5f;
    float fSin = sinf(fHalf);
    Quat_1404BA150 q;
    q.x = ax * fSin;
    q.y = ay * fSin;
    q.z = az * fSin;
    q.w = cosf(fHalf);
    return q;
}

// 0x00000001404BA290
Quat_1404BA150 sub_00000001404BA290(const Vec3_1404BA290& tAngles)
{
    Quat_1404BA150 qx = AxisAngle_1404BA290(1.0f, 0.0f, 0.0f, tAngles.x);
    Quat_1404BA150 qy = AxisAngle_1404BA290(0.0f, 1.0f, 0.0f, tAngles.y);
    Quat_1404BA150 qz = AxisAngle_1404BA290(0.0f, 0.0f, 1.0f, tAngles.z);
    return sub_00000001404BA150(Mul_1404BA290(qx, qy), qz);
}
