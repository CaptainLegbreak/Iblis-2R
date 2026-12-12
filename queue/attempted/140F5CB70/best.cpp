struct Vector4_140F5CB70
{
    Vector4_140F5CB70(float fX, float fY, float fZ, float fW) : x(fX), y(fY), z(fZ), w(fW) {}
    float x; float y; float z; float w;
};

// 0x0000000140F5CB70
Vector4_140F5CB70 sub_0000000140F5CB70(const Vector4_140F5CB70& tFirst, const Vector4_140F5CB70& tSecond)
{
    return Vector4_140F5CB70(
        tFirst.x < tSecond.x ? tFirst.x : tSecond.x,
        tFirst.y < tSecond.y ? tFirst.y : tSecond.y,
        tFirst.z < tSecond.z ? tFirst.z : tSecond.z,
        tFirst.w < tSecond.w ? tFirst.w : tSecond.w);
}
