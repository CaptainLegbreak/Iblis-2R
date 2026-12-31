struct Stream_1410087F0
{
    const char* pData;                      // 0x00
    char unk0x08[4];
    unsigned int nStride;                   // 0x0C
};
struct Int2
{
    int x;
    int y;

    Int2() {}
};
inline const Int2& At(const Stream_1410087F0* p, unsigned int n) { return *reinterpret_cast<const Int2*>(p->pData + n * p->nStride); }

// A number held in a class, as the original's vector code does.
struct Scalar { float v; };
inline Scalar Make(float f) { Scalar t; t.v = f; return t; }
inline Int2 Hermite(const Int2& a, const Int2& b, const Int2& c, const Int2& d, float t)
{
    const float t2 = t * t;
    const float t3 = t2 * t;
    const Scalar s = Make(t - t2);
    const Scalar tH11 = Make(t3 - t2);
    const float h10 = s.v + tH11.v;
    const Scalar tH01 = Make(t2 - (tH11.v + tH11.v));
    const float& h11 = tH11.v;
    const float& h01 = tH01.v;
    Int2 e;
    e.x = b.x - a.x;
    e.y = b.y - a.y;
    Int2 r;
    for (int i = 0; i < 2; ++i)
        (&r.x)[i] = (int)((&e.x)[i] * h01 + (&a.x)[i] + ((&c.x)[i] + (&e.x)[i]) * h10 + ((&d.x)[i] + (&e.x)[i]) * h11);
    return r;
}

// Blends two streams of integer vectors along a curve: for each index, reads both ends and their tangents, and writes the value between them.
// 0x00000001410076A0
bool sub_00000001410076A0(Int2* pOut, const Stream_1410087F0* pFrom, const Stream_1410087F0* pTo, const Stream_1410087F0* pTangentFrom, const Stream_1410087F0* pTangentTo,
    const unsigned int* pIndices, const float* pBlend, unsigned int nCount)
{
    Int2*& pResults = pOut;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const unsigned int nIndex = pIndices[i];
        const float t = pBlend[i];
        const Int2& a = At(pFrom, nIndex);
        const Int2& b = At(pTo, nIndex);
        const Int2& c = At(pTangentFrom, nIndex);
        const Int2& d = At(pTangentTo, nIndex);
        pResults[i] = Hermite(a, b, c, d, t);
    }
    return true;
}
