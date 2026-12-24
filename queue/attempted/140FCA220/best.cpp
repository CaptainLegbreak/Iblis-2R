#include <math.h>

struct Quat_140FCA220
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
    float w;                                // 0x0C
};

struct Vec3_140FCA220
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};

// Quaternion to Euler angles.
// 0x0000000140FCA220
Vec3_140FCA220 sub_0000000140FCA220(const Quat_140FCA220& q)
{
    float x = q.x; float y = q.y; float z = q.z; float w = q.w;
    float xx = x * x;
    float yy = y * y;
    float zz = z * z;
    float ww = w * w;
    Vec3_140FCA220 v;
    v.x = atan2f(2.0f * (y * z + w * x), ww - xx - yy + zz);
    float s = (z * x - y * w) * -2.0f;
    s = (s > -1.0f) ? s : -1.0f;
    s = (s < 1.0f) ? s : 1.0f;
    v.y = asinf(s);
    v.z = atan2f(2.0f * (x * y + w * z), ww + xx - yy - zz);
    return v;
}
