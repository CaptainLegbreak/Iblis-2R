// Quaternion product (Hamilton): this * rhs.

struct Quat_1414B75E0
{
    float x;   // 0x00
    float y;   // 0x04
    float z;   // 0x08
    float w;   // 0x0C

    Quat_1414B75E0 operator*(const Quat_1414B75E0& rhs) const;
};

// 0x00000001414B75E0
Quat_1414B75E0 Quat_1414B75E0::operator*(const Quat_1414B75E0& rhs) const
{
    Quat_1414B75E0 tResult;
    tResult.x = x * rhs.w + rhs.x * w + y * rhs.z - z * rhs.y;
    tResult.y = y * rhs.w + rhs.y * w + z * rhs.x - rhs.z * x;
    tResult.z = z * rhs.w + rhs.z * w + rhs.y * x - y * rhs.x;
    tResult.w = rhs.w * w - x * rhs.x - rhs.y * y - z * rhs.z;
    return tResult;
}
