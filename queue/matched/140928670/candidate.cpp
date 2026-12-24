// Writes each source vector split into direction and length back to the destination as direction times length.
struct Vec3_140928670
{
    float x, y, z;
};
inline Vec3_140928670 operator*(const Vec3_140928670& v, float f)
{
    Vec3_140928670 r;
    r.x = v.x * f;
    r.y = v.y * f;
    r.z = v.z * f;
    return r;
}
struct Stream_140928670
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    Vec3_140928670& At(unsigned int i) const { return *reinterpret_cast<Vec3_140928670*>(pData + i * nStride); }
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_0000000140875340(Vec3_140928670 tVector, Vec3_140928670* pDirection, float* pLength);   // 0x0000000140875340
// 0x0000000140928670
void sub_0000000140928670(Stream_140928670* pDest, const Stream_140928670* pSource)
{
    for (unsigned int i = 0; i < pSource->nCount; ++i)
    {
        Vec3_140928670 tDirection;
        float fLength;
        sub_0000000140875340(pSource->At(i), &tDirection, &fLength);
        pDest->At(i) = tDirection * fLength;
    }
}
