void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0

struct Vec4_14100CFD0 {
    float f[4];
};

struct Mat4_14100CFD0 {
    Vec4_14100CFD0 r[4];
};

// Subtracts matrix b from matrix a into pOut (four rows of four floats) and returns pOut.
// 0x000000014100CFD0
Mat4_14100CFD0* sub_000000014100CFD0(const Mat4_14100CFD0* a, Mat4_14100CFD0* pOut, const Mat4_14100CFD0* b)
{
    for (int i = 0; i < 4; ++i)
        sub_00000001403264A0(&pOut->r[i]);
    for (unsigned int i = 0; i < 4; ++i)
        for (unsigned int j = 0; j < 4; ++j)
            pOut->r[i].f[j] = a->r[i].f[j] - b->r[i].f[j];
    return pOut;
}
