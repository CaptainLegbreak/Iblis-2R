extern "C" float acosf(float);
extern "C" float sinf(float);

struct Quat_140F30260
{
    float x, y, z, w;
};

// Spherical blend from a to b by t; returns a when the two are already aligned.
// 0x0000000140F30260
Quat_140F30260 sub_0000000140F30260(const Quat_140F30260& a, const Quat_140F30260& b, float t)
{
    float fDot = b.x * a.x + b.y * a.y + b.z * a.z + b.w * a.w;
    if (fDot < 1.0f)
    {
        float fAngle = acosf(fDot);
        float fInvSin = 1.0f / sinf(fAngle);
        float fWeightA = sinf((1.0f - t) * fAngle) * fInvSin;
        float fWeightB = sinf(t * fAngle) * fInvSin;
        Quat_140F30260 q;
        q.x = b.x * fWeightB + a.x * fWeightA;
        q.y = b.y * fWeightB + a.y * fWeightA;
        q.z = b.z * fWeightB + a.z * fWeightA;
        q.w = b.w * fWeightB + a.w * fWeightA;
        return q;
    }
    return a;
}
