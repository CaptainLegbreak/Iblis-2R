struct Vec3b_140EB15B0 { signed char nX; signed char nY; signed char nZ; };
struct Vec3i_140EB15B0 { int nX; int nY; int nZ; };
// 0x0000000140EB15B0
void sub_0000000140EB15B0(const Vec3b_140EB15B0* pTable, Vec3i_140EB15B0* pOut, Vec3i_140EB15B0* pEnd, const unsigned int* pIndices)
{
    for (; pOut < pEnd; ++pOut)
    {
        const Vec3b_140EB15B0& tIn = pTable[*pIndices++];
        Vec3i_140EB15B0 tOut = { tIn.nX, tIn.nY, tIn.nZ };
        *pOut = tOut;
    }
}
