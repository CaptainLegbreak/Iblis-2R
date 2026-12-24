// Stands for the compiler's dynamic initializer (??__E) of the global identity matrix at 0x141FA2680.
struct Vec4_140041970
{
    float x, y, z, w;

    float& operator[](int i) { return (&x)[i]; }

    Vec4_140041970();   // 0x00000001402DCFB0
    // iblis: differs the vector's empty out-of-line constructor; the verified source writes it as a function returning its argument
};

struct __declspec(align(16)) Store_140F46D30
{
    Vec4_140041970 aRows[4];
};

extern Store_140F46D30 g_0000000141FA2680;   // 0x0000000141FA2680

// 0x0000000140041970
void sub_0000000140041970()
{
    Store_140F46D30 tMatrix;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            tMatrix.aRows[i][j] = 0.0f;
    for (int i = 0; i < 4; ++i)
        tMatrix.aRows[i][i] = 1.0f;
    g_0000000141FA2680 = tMatrix;
}
