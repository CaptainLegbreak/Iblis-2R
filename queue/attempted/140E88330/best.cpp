struct Matrix4_140E88330
{
    float m[16];                        // 0x00, row-major
};

// Returns the determinant of the 4x4 matrix by cofactor expansion along the first row.
// 0x0000000140E88330
float sub_0000000140E88330(const Matrix4_140E88330* pMatrix)
{
    const float* m = pMatrix->m;
    float fF = m[9] * m[14] - m[13] * m[10];
    float fE = m[13] * m[11] - m[9] * m[15];
    float fD = m[8] * m[14] - m[12] * m[10];
    float fC = m[13] * m[8] - m[9] * m[12];
    float fB = m[12] * m[11] - m[8] * m[15];
    float fA = m[10] * m[15] - m[11] * m[14];
    float fC0 = m[5] * fA + m[6] * fE + m[7] * fF;
    float fC1 = m[4] * fA + m[6] * fB + m[7] * fD;
    float fC2 = m[5] * fB - m[4] * fE + m[7] * fC;
    float fC3 = m[4] * fF - m[5] * fD + m[6] * fC;
    return fC0 * m[0] - fC1 * m[1] + fC2 * m[2] - fC3 * m[3];
}
