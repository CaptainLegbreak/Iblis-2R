#include <emmintrin.h>

// A view of elements that lie nStride bytes apart.
struct Slice_140EDE030
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

// An attribute's key; 0 is none.
struct Key_140F92FD0
{
    unsigned int nId;                       // 0x00

    __forceinline bool Empty() const { return nId == 0; }
    __forceinline bool operator==(const Key_140F92FD0& t) const { return nId == t.nId; }
};

struct Attribute_140F92FD0
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    int nUnknown10;                         // 0x10
    Key_140F92FD0 tKey;                     // 0x14
};

struct Base_140F92FD0
{
    char aPad[0x28];
    Attribute_140F92FD0* pAttributes;       // 0x28
    unsigned int nAttributes;               // 0x30
};

struct Table_140EDE030
{
    Base_140F92FD0* pBase;                  // 0x00
};
Slice_140EDE030* sub_0000000140EDE030(Table_140EDE030* pTable, Slice_140EDE030* pOut, unsigned int nIndex);   // 0x0000000140EDE030

struct Mesh_140F92FD0
{
    char aPad[0xA8];
    Table_140EDE030* pTable;                // 0xA8
    char aPadB0[0x74];
    unsigned int nFlags;                    // 0x124
};

extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern Key_140F92FD0 g_0000000141DCBE8C;   // 0x0000000141DCBE8C

// The index of the attribute with this key, the global "none" when the key is empty or not there.
static __forceinline unsigned int FindAttribute_140F92FD0(const Table_140EDE030* pTable, const Key_140F92FD0& tKey)
{
    if (!tKey.Empty())
    {
        const Base_140F92FD0& tBase = *pTable->pBase;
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
struct View_140F92FD0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

// The bits of both; the first one is copied before the other is added.
static __forceinline __m128 Or_140F92FD0(const __m128& a, const __m128& b)
{
    __m128 r[1] = { a };
    r[0] = _mm_or_ps(r[0], b);
    return r[0];
}
// Sets the high bit of each of the attribute's bytes from the masks (32 bits each, or one for all), and marks the mesh
// when a mask was set.
// 0x0000000140F92FD0
void sub_0000000140F92FD0(View_140F92FD0<const int>* pMasks, Mesh_140F92FD0* pMesh)
{
    Slice_140EDE030 tSlice;
    Table_140EDE030* pTable = pMesh->pTable;
    sub_0000000140EDE030(pTable, &tSlice, FindAttribute_140F92FD0(pTable, g_0000000141DCBE8C));
    const View_140F92FD0<unsigned char> tFlags = { reinterpret_cast<unsigned char*>(tSlice.pData), tSlice.nCount, tSlice.nStride };
    if (!tFlags.pData || tFlags.nCount == 0 || tFlags.nStride != 1)
        return;
    unsigned int nAny = 0;
    unsigned char* pTo = tFlags.pData;
    unsigned char* pStop = pTo + tFlags.nCount;
    // non-original: the end a second time, through a reference, so that it keeps its own register
    unsigned char* const& pEnd = tFlags.nCount + pTo;
    const int* pFrom = pMasks->pData;
    unsigned char* pLast = pStop - 16;
    if (pMasks->nStride)
    {
        if (pTo <= pLast)
        {
            __m128 vAny0 = _mm_setzero_ps();
            __m128 vAny1 = _mm_setzero_ps();
            if (pLast >= pTo)
            do
            {
                // non-original: two empty steps, they change only the weight the compiler gives this loop
                for (int nOnce = 1; nOnce; --nOnce) {}
                if (static_cast<int>(reinterpret_cast<long long>(pStop))) { for (int k = 1; k < 2; ++k) {} }
                const __m128 a = _mm_loadu_ps(reinterpret_cast<const float*>(pFrom));
                const __m128 b = _mm_loadu_ps(reinterpret_cast<const float*>(pFrom + 4));
                const __m128 c = _mm_loadu_ps(reinterpret_cast<const float*>(pFrom + 8));
                const __m128 d = _mm_loadu_ps(reinterpret_cast<const float*>(pFrom + 12));
                pFrom += 16;
                vAny0 = _mm_or_ps(vAny0, a);
                vAny0 = _mm_or_ps(vAny0, c);
                const __m128i vPacked = _mm_packs_epi16(_mm_packs_epi32(_mm_castps_si128(a), _mm_castps_si128(b)), _mm_packs_epi32(_mm_castps_si128(c), _mm_castps_si128(d)));
                vAny1 = _mm_or_ps(vAny1, _mm_or_ps(d, b));
                const __m128 vBits = _mm_and_ps(_mm_castsi128_ps(_mm_set1_epi32(0x80808080)), _mm_castsi128_ps(vPacked));
                _mm_storeu_ps(reinterpret_cast<float*>(pTo), _mm_or_ps(vBits, _mm_loadu_ps(reinterpret_cast<const float*>(pTo))));
                pTo += 16;
            } while (pTo <= pLast);
            __m128 vAny = _mm_or_ps(vAny1, vAny0);
            vAny = _mm_or_ps(_mm_shuffle_ps(vAny, vAny, 0x4E), vAny);
            nAny = _mm_cvtsi128_si32(_mm_castps_si128(vAny));
            vAny = _mm_shuffle_ps(vAny, vAny, 0x55);
            nAny |= _mm_cvtsi128_si32(_mm_castps_si128(vAny));
            pLast += 12;
            while (pTo <= pLast)
            {
                const unsigned char* p = reinterpret_cast<const unsigned char*>(pFrom);
                const int nBits = (((((p[12] << 8) | p[8]) << 8) | p[4]) << 8) | p[0];
                pFrom += 4;
                nAny |= nBits;
                *reinterpret_cast<unsigned int*>(pTo) |= nBits & 0x80808080;
                pTo += 4;
            }
        }
        while (pTo < pEnd)
        {
            const int nMask = *pFrom++;
            nAny |= nMask;
            *pTo++ |= static_cast<unsigned char>(nMask & 0x80);
        }
    }
    else
    {
        const unsigned char nBit = *reinterpret_cast<const unsigned char*>(pFrom) & 0x80;
        if (pTo <= pLast)
        {
            const unsigned int nBits = (((((nBit << 8) | nBit) << 8) | nBit) << 8) | nBit;
            const __m128 vBits = _mm_castsi128_ps(_mm_set1_epi32(nBits));
            while (pTo < pStop && (reinterpret_cast<unsigned long long>(pTo) & 15))
                *pTo++ |= nBit;
            pStop -= 32;
            for (; pTo <= pStop; pTo += 32)
            {
                const __m128 v0 = Or_140F92FD0(vBits, *reinterpret_cast<const __m128*>(pTo));
                const __m128 v1 = Or_140F92FD0(vBits, *reinterpret_cast<const __m128*>(pTo + 16));
                *reinterpret_cast<__m128*>(pTo) = v0;
                *reinterpret_cast<__m128*>(pTo + 16) = v1;
            }
            pStop += 28;
            for (; pTo <= pStop; pTo += 4)
                *reinterpret_cast<unsigned int*>(pTo) |= nBits;
        }
        if (pTo < pEnd)
        {
            do
            {
                *pTo |= nBit;
                pTo += 1;
            } while (pEnd > pTo);
        }
        nAny = nBit;
    }
    if (nAny)
        pMesh->nFlags |= 0x80;
}
