struct Vector3_1400D4D60
{
    float fX;
    float fY;
    float fZ;

    Vector3_1400D4D60() {}
    Vector3_1400D4D60(float x, float y, float z) : fX(x), fY(y), fZ(z) {}
    Vector3_1400D4D60 operator+(const Vector3_1400D4D60& o) const { return Vector3_1400D4D60(fX + o.fX, fY + o.fY, fZ + o.fZ); }
    Vector3_1400D4D60 operator*(float f) const { return Vector3_1400D4D60(fX * f, fY * f, fZ * f); }
};

inline Vector3_1400D4D60 Cross_1400D4D60(const Vector3_1400D4D60& a, const Vector3_1400D4D60& b)
{
    return Vector3_1400D4D60(a.fY * b.fZ - a.fZ * b.fY, a.fZ * b.fX - a.fX * b.fZ, a.fX * b.fY - a.fY * b.fX);
}

struct Quaternion_1400D4D60
{
    float fX;
    float fY;
    float fZ;
    float fW;
};

// Rotates a vector by a unit quaternion: v + 2 * (q x (q x v + w * v)).
// 0x00000001400D4D60
Vector3_1400D4D60 sub_00000001400D4D60(const Quaternion_1400D4D60& tQuat, const Vector3_1400D4D60& tVector)
{
    Vector3_1400D4D60 tAxis(tQuat.fX, tQuat.fY, tQuat.fZ);
    Vector3_1400D4D60 tCross = Cross_1400D4D60(tAxis, tVector) + tVector * tQuat.fW;
    Vector3_1400D4D60 tResult;
    tResult = Cross_1400D4D60(tAxis, tCross) * 2.0f + tVector;
    return tResult;
}
