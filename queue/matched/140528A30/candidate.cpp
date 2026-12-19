struct Quat_140528A30
{
    float x;   // 0x00
    float y;   // 0x04
    float z;   // 0x08
    float w;   // 0x0C
};

// Quaternion product: lhs * rhs.
// 0x0000000140528A30
Quat_140528A30 sub_0000000140528A30(const Quat_140528A30& a, const Quat_140528A30& b)
{
    Quat_140528A30 r;
    r.x = b.x * a.w + a.x * b.w + b.z * a.y - b.y * a.z;
    r.y = b.y * a.w - b.z * a.x + a.y * b.w + a.z * b.x;
    r.z = b.z * a.w + b.y * a.x - a.y * b.x + a.z * b.w;
    r.w = a.w * b.w - b.x * a.x - b.y * a.y - a.z * b.z;
    return r;
}
