struct Stream_1410087F0
{
    const char* pData;                      // 0x00
    char unk0x08[4];
    unsigned int nStride;                   // 0x0C
};
struct Int3
{
    int x;
    int y;
    int z;

    Int3() {}
};
inline const Int3& At(const Stream_1410087F0* p, unsigned int n) { return *reinterpret_cast<const Int3*>(p->pData + n * p->nStride); }

// A number held in a class, as the original's vector code does.
struct Scalar { float v; };
inline Scalar Make(float f) { Scalar t; t.v = f; return t; }
inline Int3 Hermite(const Int3& a, const Int3& b, const Int3& c, const Int3& d, float t)
{
    const float t2 = t * t;
    const float t3 = t2 * t;
    const Scalar s = Make(t - t2);
    const Scalar tH11 = Make(t3 - t2);
    const float h10 = s.v + tH11.v;
    const Scalar tH01 = Make(t2 - (tH11.v + tH11.v));
    const float& h11 = tH11.v;
    const float& h01 = tH01.v;
    Int3 e;
    e.x = b.x - a.x;
    e.y = b.y - a.y;
    e.z = b.z - a.z;
    Int3 r;
    for (int i = 0; i < 3; ++i)
        (&r.x)[i] = (int)((&e.x)[i] * h01 + (&a.x)[i] + ((&c.x)[i] + (&e.x)[i]) * h10 + ((&d.x)[i] + (&e.x)[i]) * h11);
    return r;
}

// Blends two streams of integer vectors along a curve: for each index, reads both ends and their tangents, and writes the value between them.
// 0x0000000141007830
bool sub_0000000141007830(Int3* pOut, const Stream_1410087F0* pFrom, const Stream_1410087F0* pTo, const Stream_1410087F0* pTangentFrom, const Stream_1410087F0* pTangentTo,
    const unsigned int* pIndices, const float* pBlend, unsigned int nCount)
{
    Int3*& pResults = pOut;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const unsigned int nIndex = pIndices[i];
        const float t = pBlend[i];
        const Int3& a = At(pFrom, nIndex);
        const Int3& b = At(pTo, nIndex);
        const Int3& c = At(pTangentFrom, nIndex);
        const Int3& d = At(pTangentTo, nIndex);
        pResults[i] = Hermite(a, b, c, d, t);
    }
    return true;
}
