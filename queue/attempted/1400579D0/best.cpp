// iblis: eh:sc
void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0

struct Vec3_00000001400579D0
{
    float f[3];
};

struct Mat3_00000001400579D0
{
    Vec3_00000001400579D0 r[3];
};

extern __declspec(align(16)) Mat3_00000001400579D0 g_0000000142621E50;   // 0x0000000142621E50

// Dynamic initialiser: sets the global 3x3 matrix to the identity.
// 0x00000001400579D0
void sub_00000001400579D0()
{
    Mat3_00000001400579D0 tMatrix;
    for (int i = 0; i < 3; ++i)
        sub_00000001403264A0(&tMatrix.r[i]);
    for (int i = 0; i < 3; ++i)
        tMatrix.r[i] = Vec3_00000001400579D0{};
    tMatrix.r[0].f[0] = 1.0f;
    tMatrix.r[1].f[1] = 1.0f;
    tMatrix.r[2].f[2] = 1.0f;
    g_0000000142621E50 = tMatrix;
}
