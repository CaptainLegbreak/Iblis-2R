// Builds a 4x4 transform from a rotation quaternion (x, y, z, w) and a translation row.
struct Vec4_140E62060
{
    float x, y, z, w;
    Vec4_140E62060();   // 0x00000001402DCFB0
    // iblis: differs the verified source writes this empty constructor as a function that returns its argument
    __forceinline Vec4_140E62060(float fX, float fY, float fZ, float fW) : x(fX), y(fY), z(fZ), w(fW) {}
};

struct Quat_140E62060
{
    float x, y, z, w;
};

struct Matrix_140E62060
{
    Vec4_140E62060 rows[4];
};

// 0x0000000140E62060
Matrix_140E62060 sub_0000000140E62060(const Quat_140E62060& q, const Vec4_140E62060& translation)
{
    const float x = q.x, y = q.y, z = q.z;
    float rotation[3][4] = {
        { 1.0f - (2.0f * z * z + 2.0f * y * y), 2.0f * (x * y) + 2.0f * (z * q.w), 2.0f * (x * z - y * q.w), 0.0f },
        { 2.0f * (x * y - z * q.w), 1.0f - (2.0f * z * z + 2.0f * x * x), 2.0f * (y * z) + 2.0f * (x * q.w), 0.0f },
        { 2.0f * (x * z) + 2.0f * (y * q.w), 2.0f * (y * z - x * q.w), 1.0f - (2.0f * x * x + 2.0f * y * y), 0.0f },
    };
    Matrix_140E62060 m;
    for (int i = 0; i < 3; ++i)
        m.rows[i] = *reinterpret_cast<const Vec4_140E62060*>(rotation[i]);
    m.rows[3] = translation;
    return m;
}
