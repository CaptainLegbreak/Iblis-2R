// iblis: std:c++17
struct Vec3_140F60AC0
{
    float a[3];
};

inline Vec3_140F60AC0* Add(Vec3_140F60AC0* pSum, const Vec3_140F60AC0* const& pA, const Vec3_140F60AC0* pB)
{
    Vec3_140F60AC0& tSum = *pSum;
    tSum.a[0] = pA->a[0] + pB->a[0];
    tSum.a[1] = pA->a[1] + pB->a[1];
    tSum.a[2] = pA->a[2] + pB->a[2];
    return pSum;
}

// A strided view over 12-byte vectors.
struct View_140F60AC0
{
    char* pData;            // 0x00
    unsigned int nCount;    // 0x08
    unsigned int nStride;   // 0x0C
    Vec3_140F60AC0& operator[](unsigned int i) const { return *(Vec3_140F60AC0*)(pData + i * nStride); }
};

// Adds two strided vector views element by element into the output view.
// 0x0000000140F60AC0
void sub_0000000140F60AC0(View_140F60AC0* pOut, const View_140F60AC0* pLeft, const View_140F60AC0* pRight)
{
    for (unsigned int i = 0; i < pOut->nCount; ++i)
    {
        Vec3_140F60AC0 tSum;
        (*pOut)[i] = *Add(&tSum, &(*pRight)[i], &(*pLeft)[i]);
    }
}
