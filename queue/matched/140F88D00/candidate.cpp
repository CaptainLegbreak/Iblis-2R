void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0

struct Vec4_140F88D00 {
    float f[4];
};

struct Mat4_140F88D00 {
    Vec4_140F88D00 r[4];
};

// Subtracts matrix b from matrix a into pOut (four rows of four floats) and returns pOut.
// 0x0000000140F88D00
Mat4_140F88D00* sub_0000000140F88D00(const Mat4_140F88D00* a, Mat4_140F88D00* pOut, const Mat4_140F88D00* b)
{
    for (int i = 0; i < 4; ++i)
        sub_00000001402DCFB0(&pOut->r[i]);
    for (unsigned int i = 0; i < 4; ++i)
        for (unsigned int j = 0; j < 4; ++j)
            pOut->r[i].f[j] = a->r[i].f[j] - b->r[i].f[j];
    return pOut;
}
