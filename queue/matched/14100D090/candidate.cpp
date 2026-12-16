// A quaternion's inverse: its conjugate scaled by one over its squared length.
struct Quat_14100D090
{
    float x;   // 0x00
    float y;   // 0x04
    float z;   // 0x08
    float w;   // 0x0C

    Quat_14100D090 Inverse() const;
};

// 0x000000014100D090
Quat_14100D090 Quat_14100D090::Inverse() const
{
    float fInv = 1.0f / (x * x + y * y + z * z + w * w);
    Quat_14100D090 tResult;
    tResult.x = -fInv * x;
    tResult.y = -fInv * y;
    tResult.z = -fInv * z;
    tResult.w = w * fInv;
    return tResult;
}
