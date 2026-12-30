// iblis: fp:fast
#include <emmintrin.h>
#include <string.h>
#include <new>
static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }

// A view of elements that lie nStride bytes apart.
struct Slice_140911CF0
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    enum None { NONE };
    __forceinline Slice_140911CF0(None) {}
    __forceinline Slice_140911CF0() : pData(nullptr), nStride(0), nCount(0) {}
    __forceinline Slice_140911CF0(char* pInData, unsigned int nInCount, unsigned int nInStride) : pData(pInData), nCount(nInCount), nStride(nInStride) {}
    __forceinline Slice_140911CF0(const Slice_140911CF0& t) : pData(t.pData), nCount(t.nCount), nStride(t.nStride) {}
    __forceinline void Assign(const Slice_140911CF0& t) { _mm_storeu_ps(reinterpret_cast<float*>(this), _mm_loadu_ps(reinterpret_cast<const float*>(&t))); }
    __forceinline unsigned int Size() const { return nStride ? nStride * nCount : 4; }
};

// An attribute's key; 0 is none.
struct Key_140FCB180
{
    unsigned int nId;                       // 0x00

    __forceinline bool Empty() const { return nId == 0; }
    __forceinline bool operator==(const Key_140FCB180& t) const { return nId == t.nId; }
};

struct Attribute_140FCB180
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    int nUnknown10;                         // 0x10
    Key_140FCB180 tKey;                     // 0x14
};

struct Guid_140FCB180
{
    unsigned int nIndex;                    // 0x00
};

extern Guid_140FCB180 g_0000000141C48F60;   // 0x0000000141C48F60
struct Base_140FCB180
{
    char aPad[0x28];
    Attribute_140FCB180* pAttributes;       // 0x28
    unsigned int nAttributes;               // 0x30

    __forceinline Guid_140FCB180 Find(const Key_140FCB180& tKey) const
    {
        if (!tKey.Empty())
        {
            unsigned int i = 0;
            VanishingLoop(1);
            if (i < nAttributes)
            {
                do
                {
                    if (tKey == pAttributes[i].tKey)
                        { Guid_140FCB180 t = { i }; return t; }
                    ++i;
                } while (i < nAttributes);
            }
        }
        return g_0000000141C48F60;
    }
};

struct Table_140911CF0
{
    Base_140FCB180* pBase;                  // 0x00
    unsigned int nFirst;                    // 0x08
    unsigned int nCount;                    // 0x0C

};

extern Key_140FCB180 g_0000000141DCC110;   // 0x0000000141DCC110
extern Key_140FCB180 g_0000000141DCBE88;   // 0x0000000141DCBE88

// The index of the attribute with this key, the global "none" when the key is empty or not there.

static __forceinline Slice_140911CF0 GetEntry_140FCB180(const Base_140FCB180* pBase, unsigned int nIndex)
{
    const Attribute_140FCB180* pEntry = &pBase->pAttributes[nIndex];
    if (pEntry->pData && pEntry->nStride - 1 > 2 && pEntry->nCount)
        return Slice_140911CF0(pEntry->pData, pEntry->nCount, pEntry->nStride);
    return Slice_140911CF0();
}
// non-original: the verified body of this callee is in the unit, the link knew which registers it leaves alone
// 0x0000000140911CF0
static __declspec(noinline) Slice_140911CF0* sub_0000000140911CF0(Table_140911CF0* pTable, Slice_140911CF0* pOut, Guid_140FCB180 nIndex)
{
    pOut = new (pOut) Slice_140911CF0();
    if (!pTable->pBase || nIndex.nIndex == g_0000000141C48F60.nIndex || !pTable->nCount)
        return pOut;
    pOut->Assign(GetEntry_140FCB180(pTable->pBase, nIndex.nIndex));
    if (pOut->pData && pOut->nCount)
        pOut->Assign(Slice_140911CF0(pOut->pData + pOut->nStride * pTable->nFirst, pTable->nCount, pOut->nStride));
    return pOut;
}

// The attribute's elements that belong to the table (as 0x140911CF0).
static __forceinline Slice_140911CF0 GetSlice_140FCB180(const Table_140911CF0* pTable, const Guid_140FCB180 nIndex, const Base_140FCB180* pBase)
{
    Slice_140911CF0 t;
    if (!pBase || nIndex.nIndex == g_0000000141C48F60.nIndex || !pTable->nCount)
        return t;
    t = (GetEntry_140FCB180(pBase, nIndex.nIndex));
    if (t.pData && t.nCount)
        t = (Slice_140911CF0(t.pData + t.nStride * pTable->nFirst, pTable->nCount, t.nStride));
    return t;
}

static __forceinline void GetSliceTo_140FCB180(Slice_140911CF0& t, const Table_140911CF0* pTable, const Guid_140FCB180 nIndex, const Base_140FCB180* pBase)
{
    t = Slice_140911CF0();
    if (!pBase || nIndex.nIndex == g_0000000141C48F60.nIndex || !pTable->nCount)
        return;
    t = (GetEntry_140FCB180(pBase, nIndex.nIndex));
    if (t.pData && t.nCount)
        t = (Slice_140911CF0(t.pData + t.nStride * pTable->nFirst, pTable->nCount, t.nStride));
    return;
}

static __forceinline __m128 MulAdd_140FCB180(const __m128& vScale, const float* pFrom, const float* pTo)
{
    return _mm_add_ps(_mm_mul_ps(vScale, *reinterpret_cast<const __m128*>(pFrom)), *reinterpret_cast<const __m128*>(pTo));
}
static __forceinline __m128 MulAddU_140FCB180(const __m128& vScale, const float* pFrom, const float* pTo)
{
    return _mm_add_ps(_mm_mul_ps(vScale, _mm_loadu_ps(pFrom)), _mm_loadu_ps(pTo));
}
// A typed view of the same elements.
template <typename T>
struct View_140FCB180
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline unsigned int Size() const { return nStride ? nStride * nCount : static_cast<unsigned int>(sizeof(T)); }
};
void sub_0000000140FCB180(Table_140911CF0* pTable, float fScale);   // 0x0000000140FCB180

// Adds the values of one attribute (one for all when its stride is 0), each times its own scale, to those of another.
// 0x0000000140FCB3D0
void sub_0000000140FCB3D0(Table_140911CF0* pTable, float fScale, const Slice_140911CF0* pScales)
{
    if (pScales->nStride == 0 || fScale == 0.0f)
        return sub_0000000140FCB180(pTable, fScale * *reinterpret_cast<const float*>(pScales->pData));
    Slice_140911CF0 tGot(Slice_140911CF0::NONE);
    Slice_140911CF0 tTo;
    sub_0000000140911CF0(pTable, &tGot, pTable->pBase->Find(g_0000000141DCC110));
    tTo.pData = tGot.pData;
    tTo.nCount = tGot.nCount;
    tTo.nStride = tGot.nStride;
    const Base_140FCB180* pBase = pTable->pBase;
    const Guid_140FCB180 nFrom = pBase->Find(g_0000000141DCBE88);
    Slice_140911CF0 tFrom;
    tFrom = GetSlice_140FCB180(pTable, nFrom, pBase);
    const float* pScale = reinterpret_cast<const float*>(pScales->pData);
    float* pTo = reinterpret_cast<float*>(tTo.pData);
    float* pLast = reinterpret_cast<float*>(tTo.pData + tTo.Size());
    float* pEnd = pLast;
    const float* pFrom = reinterpret_cast<const float*>(tFrom.pData);
    const unsigned int nStep = tFrom.nStride;
    const __m128 vScale = _mm_set1_ps(fScale);
    pLast -= 16;
    for (; pTo <= pLast; pTo += 16)
    {
        const __m128 s0 = _mm_mul_ps(vScale, *reinterpret_cast<const __m128*>(pScale));
        const __m128 s1 = _mm_mul_ps(vScale, *reinterpret_cast<const __m128*>(pScale + 4));
        const __m128 s2 = _mm_mul_ps(vScale, *reinterpret_cast<const __m128*>(pScale + 8));
        const __m128 s3 = _mm_mul_ps(vScale, *reinterpret_cast<const __m128*>(pScale + 12));
        pScale += 16;
        const __m128 a0 = MulAdd_140FCB180(s0, pFrom, pTo);
        const __m128 a1 = MulAdd_140FCB180(s1, pFrom + 4, pTo + 4);
        const __m128 a2 = MulAdd_140FCB180(s2, pFrom + 8, pTo + 8);
        const __m128 a3 = MulAdd_140FCB180(s3, pFrom + 12, pTo + 12);
        pFrom = reinterpret_cast<const float*>(reinterpret_cast<const char*>(pFrom) + nStep * 16);
        _mm_storeu_ps(pTo, a0);
        _mm_storeu_ps(pTo + 4, a1);
        _mm_storeu_ps(pTo + 8, a2);
        _mm_storeu_ps(pTo + 12, a3);
    }
    float* const pEnd2 = pEnd;
    pEnd = pEnd2 - 4;
    for (; pTo <= pEnd; pTo += 4)
    {
        const __m128 s = _mm_mul_ps(vScale, *reinterpret_cast<const __m128*>(pScale));
        pScale += 4;
        const __m128 a = MulAdd_140FCB180(s, pFrom, pTo);
        pFrom = reinterpret_cast<const float*>(reinterpret_cast<const char*>(pFrom) + nStep * 4);
        _mm_storeu_ps(pTo, a);
    }
    for (; pTo < pEnd2; ++pTo)
    {
        const __m128 s = _mm_mul_ss(_mm_load_ss(pScale), vScale);
        ++pScale;
        const __m128 a = _mm_add_ss(_mm_mul_ss(_mm_load_ss(pFrom), s), _mm_load_ss(pTo));
        pFrom = reinterpret_cast<const float*>(reinterpret_cast<const char*>(pFrom) + nStep);
        _mm_store_ss(pTo, a);
    }
}
