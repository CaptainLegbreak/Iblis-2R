struct Stream_1410087F0
{
    const char* pData;                      // 0x00
    char unk0x08[4];
    unsigned int nStride;                   // 0x0C
};
struct Float3
{
    float v[3];

    Float3() {}
};
inline Float3 Add(const Float3& a, const Float3& b) { Float3 r; r.v[0] = a.v[0] + b.v[0]; r.v[1] = a.v[1] + b.v[1]; r.v[2] = a.v[2] + b.v[2]; return r; }
inline Float3 Sub(const Float3& a, const Float3& b) { Float3 r; r.v[0] = a.v[0] - b.v[0]; r.v[1] = a.v[1] - b.v[1]; r.v[2] = a.v[2] - b.v[2]; return r; }
inline Float3 Mul(const Float3& a, float f) { Float3 r; r.v[0] = a.v[0] * f; r.v[1] = a.v[1] * f; r.v[2] = a.v[2] * f; return r; }
inline Float3 operator+(const Float3& a, const Float3& b) { Float3 r; for (int i = 0; i < 3; ++i) r.v[i] = a.v[i] + b.v[i]; return r; }
inline Float3 operator-(const Float3& a, const Float3& b) { Float3 r; for (int i = 0; i < 3; ++i) r.v[i] = a.v[i] - b.v[i]; return r; }
inline Float3 operator*(const Float3& a, float f) { Float3 r; for (int i = 0; i < 3; ++i) r.v[i] = a.v[i] * f; return r; }
inline const Float3& At(const Stream_1410087F0* p, unsigned int n) { return *reinterpret_cast<const Float3*>(p->pData + n * p->nStride); }

// A number held in a class, as the original's vector code does.
struct Scalar { float v; };
inline Scalar Make(float f) { Scalar t; t.v = f; return t; }
inline Float3 Hermite(const Float3& a, const Float3& b, const Float3& c, const Float3& d, float t)
{
    const float t2 = t * t;
    const float t3 = t2 * t;
    const Scalar s = Make(t - t2);
    const Scalar tH11 = Make(t3 - t2);
    const float h10 = s.v + tH11.v;
    const Scalar tH01 = Make(t2 - (tH11.v + tH11.v));
    const float& h11 = tH11.v;
    const float h01 = tH01.v;
    Float3 e;
    for (int i = 0; i < 3; ++i)
        e.v[i] = b.v[i] - a.v[i];
    Float3 r;
    for (int i = 0; i < 3; ++i)
        r.v[i] = e.v[i] * h01 + a.v[i] + (c.v[i] + e.v[i]) * h10 + (d.v[i] + e.v[i]) * h11;
    return r;
}

// Blends two streams of vectors along a curve: for each index, reads both ends and their tangents, and writes the value between them.
// 0x00000001410089C0
bool sub_00000001410089C0(Float3* pOut, const Stream_1410087F0* pFrom, const Stream_1410087F0* pTo, const Stream_1410087F0* pTangentFrom, const Stream_1410087F0* pTangentTo,
    const unsigned int* pIndices, const float* pBlend, unsigned int nCount)
{
    Float3*& pResults = pOut;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const unsigned int nIndex = pIndices[i];
        const float t = pBlend[i];
        const Float3& a = At(pFrom, nIndex);
        const Float3& b = At(pTo, nIndex);
        const Float3& c = At(pTangentFrom, nIndex);
        const Float3& d = At(pTangentTo, nIndex);
        *pOut++ = Hermite(a, b, c, d, t);
    }
    return true;
}
