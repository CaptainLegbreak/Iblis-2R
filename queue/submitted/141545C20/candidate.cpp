// Quaternion product (Hamilton): this * rhs.

struct Quat_141545C20
{
    float x;   // 0x00
    float y;   // 0x04
    float z;   // 0x08
    float w;   // 0x0C

    Quat_141545C20 operator*(const Quat_141545C20& rhs) const;
};

// 0x0000000141545C20
Quat_141545C20 Quat_141545C20::operator*(const Quat_141545C20& rhs) const
{
    Quat_141545C20 tResult;
    tResult.x = x * rhs.w + rhs.x * w + y * rhs.z - z * rhs.y;
    tResult.y = y * rhs.w + rhs.y * w + z * rhs.x - rhs.z * x;
    tResult.z = z * rhs.w + rhs.z * w + rhs.y * x - y * rhs.x;
    tResult.w = rhs.w * w - x * rhs.x - rhs.y * y - z * rhs.z;
    return tResult;
}
