// Stands for the compiler's dynamic initializer (??__E) of the global identity matrix at 0x142091C90.
struct Vec4_140041A20
{
    float x, y, z, w;

    float& operator[](int i) { return (&x)[i]; }

    Vec4_140041A20();   // 0x00000001403264A0
    // iblis: differs the vector's empty out-of-line constructor; the verified source writes it as a function returning its argument
};

struct __declspec(align(16)) Matrix_140041A20
{
    Vec4_140041A20 aRows[4];
};

extern Matrix_140041A20 g_0000000142091C90;   // 0x0000000142091C90
// iblis: differs the global is the identity matrix; another unit reads it through a placeholder store type

// 0x0000000140041A20
void sub_0000000140041A20()
{
    Matrix_140041A20 tMatrix;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            tMatrix.aRows[i][j] = 0.0f;
    for (int i = 0; i < 4; ++i)
        tMatrix.aRows[i][i] = 1.0f;
    g_0000000142091C90 = tMatrix;
}
