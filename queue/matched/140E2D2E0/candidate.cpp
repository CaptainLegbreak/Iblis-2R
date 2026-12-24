struct Vec3b_140E2D2E0 { signed char nX; signed char nY; signed char nZ; };
struct Vec3i_140E2D2E0 { int nX; int nY; int nZ; };
// 0x0000000140E2D2E0
void sub_0000000140E2D2E0(const Vec3b_140E2D2E0* pTable, Vec3i_140E2D2E0* pOut, Vec3i_140E2D2E0* pEnd, const unsigned int* pIndices)
{
    for (; pOut < pEnd; ++pOut)
    {
        const Vec3b_140E2D2E0& tIn = pTable[*pIndices++];
        Vec3i_140E2D2E0 tOut = { tIn.nX, tIn.nY, tIn.nZ };
        *pOut = tOut;
    }
}
