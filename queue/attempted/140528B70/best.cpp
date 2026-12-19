// Quaternion from Euler angles: one rotation about each axis from half the angle, combined x, then y, then z.

extern "C" float __cdecl sinf(float x);
extern "C" float __cdecl cosf(float x);

struct Quat_140528A30
{
    float x;   // 0x00
    float y;   // 0x04
    float z;   // 0x08
    float w;   // 0x0C
};

struct Vec3_140528B70
{
    float x, y, z;
};

Quat_140528A30 sub_0000000140528A30(const Quat_140528A30& a, const Quat_140528A30& b); // 0x0000000140528A30

// The quaternion product above, which LTCG inlined for the first pair.
__forceinline Quat_140528A30 Mul_140528B70(const Quat_140528A30& a, const Quat_140528A30& b)
{
    Quat_140528A30 r;
    r.x = b.x * a.w + a.x * b.w + b.z * a.y - b.y * a.z;
    r.y = b.y * a.w - b.z * a.x + a.y * b.w + a.z * b.x;
    r.z = b.z * a.w + b.y * a.x - a.y * b.x + a.z * b.w;
    r.w = a.w * b.w - b.x * a.x - b.y * a.y - a.z * b.z;
    return r;
}

__forceinline Quat_140528A30 AxisAngle_140528B70(float ax, float ay, float az, float fAngle)
{
    float fHalf = fAngle * 0.5f;
    float fSin = sinf(fHalf);
    Quat_140528A30 q;
    q.x = ax * fSin;
    q.y = ay * fSin;
    q.z = az * fSin;
    q.w = cosf(fHalf);
    return q;
}

// 0x0000000140528B70
Quat_140528A30 sub_0000000140528B70(const Vec3_140528B70& tAngles)
{
    Quat_140528A30 qx = AxisAngle_140528B70(1.0f, 0.0f, 0.0f, tAngles.x);
    Quat_140528A30 qy = AxisAngle_140528B70(0.0f, 1.0f, 0.0f, tAngles.y);
    Quat_140528A30 qz = AxisAngle_140528B70(0.0f, 0.0f, 1.0f, tAngles.z);
    return sub_0000000140528A30(Mul_140528B70(qx, qy), qz);
}
