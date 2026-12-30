#include <emmintrin.h>
#include <cstring>

// A view of elements that lie nStride bytes apart.
struct Slice_140EDE030
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

// An attribute's key; 0 is none.
struct Key_140F932E0
{
    unsigned int nId;                       // 0x00

    __forceinline bool Empty() const { return nId == 0; }
    __forceinline bool operator==(const Key_140F932E0& t) const { return nId == t.nId; }
};

struct Attribute_140F932E0
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    int nUnknown10;                         // 0x10
    Key_140F932E0 tKey;                     // 0x14
};

struct Base_140F932E0
{
    char aPad[0x28];
    Attribute_140F932E0* pAttributes;       // 0x28
    unsigned int nAttributes;               // 0x30
};

struct Table_140EDE030
{
    Base_140F932E0* pBase;                  // 0x00
};
Slice_140EDE030* sub_0000000140EDE030(Table_140EDE030* pTable, Slice_140EDE030* pOut, unsigned int nIndex);   // 0x0000000140EDE030

struct Mesh_140F932E0
{
    char aPad[0xA8];
    Table_140EDE030* pTable;                // 0xA8
};

extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern Key_140F932E0 g_0000000141DCBE8C;   // 0x0000000141DCBE8C

// The index of the attribute with this key, the global "none" when the key is empty or not there.
static __forceinline unsigned int FindAttribute_140F932E0(const Table_140EDE030* pTable, const Key_140F932E0& tKey)
{
    if (!tKey.Empty())
    {
        const Base_140F932E0& tBase = *pTable->pBase;
        unsigned int i = 0;
        if (i < tBase.nAttributes)
        {
            do
            {
                if (tKey == tBase.pAttributes[i].tKey)
                    return i;
                ++i;
            } while (i < tBase.nAttributes);
        }
    }
    return g_0000000141C48F60;
}

// A typed view of elements that lie nStride bytes apart.
template <typename T>
struct View_140F932E0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline bool Empty() const { return !pData || !nCount; }
    __forceinline unsigned int Count() const { return nCount; }
    __forceinline unsigned int Size() const { return nStride ? nStride * nCount : static_cast<unsigned int>(sizeof(T)); }
    __forceinline T& operator[](unsigned int n) const { return *reinterpret_cast<T*>(reinterpret_cast<char*>(pData) + n * nStride); }
    __forceinline void Clear()
    {
        if (Empty())
            return;
        if (nStride != sizeof(T))
        {
            for (unsigned int i = 0; i < nCount; ++i)
                (*this)[i] = 0;
        }
        else
            memset(pData, 0, nCount * static_cast<unsigned int>(sizeof(T)));
    }
};

// Four floats, or four masks of 32 bits.
struct Float4_140F932E0
{
    __m128 v;

    __forceinline Float4_140F932E0(const __m128& t) : v(t) {}
    __forceinline operator const __m128&() const { return v; }
    template <int N> __forceinline Float4_140F932E0 Swizzle() const { return Float4_140F932E0(_mm_shuffle_ps(v, v, N)); }
};

static __forceinline __m128 Not_140F932E0(const __m128& t)
{
    __m128 r = _mm_castsi128_ps(_mm_set1_epi32(-1));
    r = _mm_xor_ps(r, t);
    return r;
}
static __forceinline __m128i IsZero_140F932E0(const __m128i& t)
{
    __m128i r = _mm_setzero_si128();
    r = _mm_cmpeq_epi32(r, t);
    return r;
}
// All ones in each lane where v has one of the bits.
static __forceinline __m128 HasBits_140F932E0(__m128 v, __m128 vBits)
{
    return Not_140F932E0(_mm_castsi128_ps(IsZero_140F932E0(_mm_castps_si128(_mm_and_ps(v, vBits)))));
}

// Turns the high bit of each of the attribute's bytes into a mask of 32 bits; clears the masks when the attribute isn't there.
// 0x0000000140F932E0
void sub_0000000140F932E0(View_140F932E0<int>* pMasks, Mesh_140F932E0* pMesh)
{
    Table_140EDE030* pTable = pMesh->pTable;
    Slice_140EDE030 tSlice;
    sub_0000000140EDE030(pTable, &tSlice, FindAttribute_140F932E0(pTable, g_0000000141DCBE8C));
    const View_140F932E0<const unsigned char>& tFlags = reinterpret_cast<const View_140F932E0<const unsigned char>&>(tSlice);
    if (!tFlags.Empty() && tFlags.nStride == 1)
    {
        const unsigned char* pFrom = tFlags.pData;
        int* pTo = pMasks->pData;
        int* pEnd = reinterpret_cast<int*>(reinterpret_cast<char*>(pTo) + pMasks->Size());
        int* pLast = pEnd - 16;
        int* pLast16 = pEnd - 16;
        if (pTo <= pLast)
        {
            const __m128 vBits = _mm_castsi128_ps(_mm_set_epi32(0x80000000, 0x800000, 0x8000, 0x80));
            for (; pTo <= pLast16; pTo += 16)
            {
                const Float4_140F932E0 v = _mm_loadu_ps(reinterpret_cast<const float*>(pFrom));
                pFrom += 16;
                __m128 aMasks[4] = { HasBits_140F932E0(v.Swizzle<0x00>(), vBits), HasBits_140F932E0(v.Swizzle<0x55>(), vBits), HasBits_140F932E0(v.Swizzle<0xAA>(), vBits), HasBits_140F932E0(v.Swizzle<0xFF>(), vBits) };
                for (int k = 0; k < 4; ++k)
                    *reinterpret_cast<__m128*>(pTo + k * 4) = aMasks[k];
            }
            pLast += 12;
            for (; pTo <= pLast; pTo += 4)
            {
                _mm_storeu_ps(reinterpret_cast<float*>(pTo), HasBits_140F932E0(_mm_castsi128_ps(_mm_set1_epi32(*reinterpret_cast<const int*>(pFrom))), vBits));
                pFrom += 4;
            }
        }
        while (pTo < pEnd)
            *pTo++ = -static_cast<int>((*pFrom++ & 0x80) != 0);
    }
    else
        pMasks->Clear();
}
