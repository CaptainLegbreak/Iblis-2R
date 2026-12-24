typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; } __m128;

extern __m128 g_0000000141578370;   // 0x0000000141578370

struct Matrix_14071B4E0
{
    __m128 aRows[4];
};

static __forceinline __m128 MakeVector3_14071B4E0(float fX, float fY, float fZ)
{
    __m128 v;
    v.m128_f32[0] = fX;
    v.m128_f32[1] = fY;
    v.m128_f32[2] = fZ;
    v.m128_f32[3] = 0.0f;
    return v;
}

// Moves an inertia tensor away from the centre of mass by an offset (the parallel axis rule): adds
// fMass * (|d|^2 I - d d^T) to the upper 3x3 of tInertia and gives a full matrix with an identity last row.
// 0x000000014071B4E0
Matrix_14071B4E0 sub_000000014071B4E0(const Matrix_14071B4E0& tInertia, const __m128& tOffset, float fMass)
{
    __m128 tRow0 = tInertia.aRows[0];
    __m128 tD = tOffset;
    float fX = tD.m128_f32[0];
    float fY = tD.m128_f32[1];
    float fZ = tD.m128_f32[2];
    float f01 = tRow0.m128_f32[1] - fX * fMass * fY;
    float f02 = tRow0.m128_f32[2] - fX * fMass * fZ;
    __m128 tRow1 = tInertia.aRows[1];
    __m128 tRow2 = tInertia.aRows[2];
    float f12 = tRow1.m128_f32[2] - fY * fMass * fZ;
    float fXX = fX * fX;
    float fYY = fY * fY;
    float fZZ = fZ * fZ;
    float f00 = (fYY + fZZ) * fMass + tRow0.m128_f32[0];
    float f11 = (fXX + fZZ) * fMass + tRow1.m128_f32[1];
    float f22 = (fXX + fYY) * fMass + tRow2.m128_f32[2];
    Matrix_14071B4E0 tResult;
    tResult.aRows[0] = MakeVector3_14071B4E0(f00, f01, f02);
    tResult.aRows[1] = MakeVector3_14071B4E0(f01, f11, f12);
    tResult.aRows[2] = MakeVector3_14071B4E0(f02, f12, f22);
    tResult.aRows[3] = g_0000000141578370;
    return tResult;
}
