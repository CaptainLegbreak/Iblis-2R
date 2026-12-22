// Writes each source vector split into direction and length back to the destination as direction times length.
struct Vec3_14099B2B0
{
    float x, y, z;
};
inline Vec3_14099B2B0 operator*(const Vec3_14099B2B0& v, float f)
{
    Vec3_14099B2B0 r;
    r.x = v.x * f;
    r.y = v.y * f;
    r.z = v.z * f;
    return r;
}
struct Stream_14099B2B0
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    Vec3_14099B2B0& At(unsigned int i) const { return *reinterpret_cast<Vec3_14099B2B0*>(pData + i * nStride); }
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_00000001408E6770(Vec3_14099B2B0 tVector, Vec3_14099B2B0* pDirection, float* pLength);   // 0x00000001408E6770
// 0x000000014099B2B0
void sub_000000014099B2B0(Stream_14099B2B0* pDest, const Stream_14099B2B0* pSource)
{
    for (unsigned int i = 0; i < pSource->nCount; ++i)
    {
        Vec3_14099B2B0 tDirection;
        float fLength;
        sub_00000001408E6770(pSource->At(i), &tDirection, &fLength);
        pDest->At(i) = tDirection * fLength;
    }
}
