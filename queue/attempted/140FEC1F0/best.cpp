// Rotates a vector by a unit quaternion: c = q x v, v' = v + 2 (q x c) + 2w c.
struct Vector3_140FEC1F0
{
    float x;
    float y;
    float z;

    Vector3_140FEC1F0() {}
    Vector3_140FEC1F0(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    Vector3_140FEC1F0 operator+(const Vector3_140FEC1F0& o) const { return Vector3_140FEC1F0(x + o.x, y + o.y, z + o.z); }
    Vector3_140FEC1F0 operator*(float f) const { return Vector3_140FEC1F0(x * f, y * f, z * f); }
};

inline Vector3_140FEC1F0 Cross_140FEC1F0(const Vector3_140FEC1F0& a, const Vector3_140FEC1F0& b)
{
    return Vector3_140FEC1F0(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

struct Quaternion_140FEC1F0
{
    float x;
    float y;
    float z;
    float w;

    Vector3_140FEC1F0 Rotate(const Vector3_140FEC1F0& v) const;
};

// 0x0000000140FEC1F0
Vector3_140FEC1F0 Quaternion_140FEC1F0::Rotate(const Vector3_140FEC1F0& v) const
{
    const Vector3_140FEC1F0 q(x, y, z);
    const Vector3_140FEC1F0 c = Cross_140FEC1F0(q, v);
    return v + Cross_140FEC1F0(q, c) * 2.0f + c * (w * 2.0f);
}
