struct Vector3_1400BD5D0
{
    float fX;
    float fY;
    float fZ;

    Vector3_1400BD5D0() {}
    Vector3_1400BD5D0(float x, float y, float z) : fX(x), fY(y), fZ(z) {}
    Vector3_1400BD5D0 operator+(const Vector3_1400BD5D0& o) const { return Vector3_1400BD5D0(fX + o.fX, fY + o.fY, fZ + o.fZ); }
    Vector3_1400BD5D0 operator*(float f) const { return Vector3_1400BD5D0(fX * f, fY * f, fZ * f); }
};

inline Vector3_1400BD5D0 Cross_1400BD5D0(const Vector3_1400BD5D0& a, const Vector3_1400BD5D0& b)
{
    return Vector3_1400BD5D0(a.fY * b.fZ - a.fZ * b.fY, a.fZ * b.fX - a.fX * b.fZ, a.fX * b.fY - a.fY * b.fX);
}

struct Quaternion_1400BD5D0
{
    float fX;
    float fY;
    float fZ;
    float fW;
};

// Rotates a vector by a unit quaternion: v + 2 * (q x (q x v + w * v)).
// 0x00000001400BD5D0
Vector3_1400BD5D0 sub_00000001400BD5D0(const Quaternion_1400BD5D0& tQuat, const Vector3_1400BD5D0& tVector)
{
    Vector3_1400BD5D0 tAxis(tQuat.fX, tQuat.fY, tQuat.fZ);
    Vector3_1400BD5D0 tCross = Cross_1400BD5D0(tAxis, tVector) + tVector * tQuat.fW;
    Vector3_1400BD5D0 tResult;
    tResult = Cross_1400BD5D0(tAxis, tCross) * 2.0f + tVector;
    return tResult;
}
