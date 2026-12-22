#include <math.h>

struct Quat_14104E4F0
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
    float w;                                // 0x0C
};

struct Vec3_14104E4F0
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};

// Quaternion to Euler angles.
// 0x000000014104E4F0
Vec3_14104E4F0 sub_000000014104E4F0(const Quat_14104E4F0& q)
{
    float x = q.x; float y = q.y; float z = q.z; float w = q.w;
    float xx = x * x;
    float yy = y * y;
    float zz = z * z;
    float ww = w * w;
    Vec3_14104E4F0 v;
    v.x = atan2f(2.0f * (y * z + w * x), ww - xx - yy + zz);
    float s = (z * x - y * w) * -2.0f;
    s = (s > -1.0f) ? s : -1.0f;
    s = (s < 1.0f) ? s : 1.0f;
    v.y = asinf(s);
    v.z = atan2f(2.0f * (x * y + w * z), ww + xx - yy - zz);
    return v;
}
