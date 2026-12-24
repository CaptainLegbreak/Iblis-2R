// Rotates a vector by a unit quaternion: c = q x v, v' = v + 2 (q x c) + 2w c.
struct Vector3_140F67F20
{
    float x;
    float y;
    float z;

    Vector3_140F67F20() {}
    Vector3_140F67F20(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    Vector3_140F67F20 operator+(const Vector3_140F67F20& o) const { return Vector3_140F67F20(x + o.x, y + o.y, z + o.z); }
    Vector3_140F67F20 operator*(float f) const { return Vector3_140F67F20(x * f, y * f, z * f); }
};

inline Vector3_140F67F20 Cross_140F67F20(const Vector3_140F67F20& a, const Vector3_140F67F20& b)
{
    return Vector3_140F67F20(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

struct Quaternion_140F67F20
{
    float x;
    float y;
    float z;
    float w;

    Vector3_140F67F20 Rotate(const Vector3_140F67F20& v) const;
};

// 0x0000000140F67F20
Vector3_140F67F20 Quaternion_140F67F20::Rotate(const Vector3_140F67F20& v) const
{
    const Vector3_140F67F20 q(x, y, z);
    const Vector3_140F67F20 c = Cross_140F67F20(q, v);
    return v + Cross_140F67F20(q, c) * 2.0f + c * (w * 2.0f);
}
