#include <string.h>
#include <emmintrin.h>

struct Quad_141024780
{
    float a[4];
};
struct QuadM_141024780
{
    __m128 m;
    __forceinline QuadM_141024780() : m(_mm_setzero_ps()) {}
};

// A row of 16-byte entries that stand nStride bytes apart.
struct Stream_141024780
{
    char* pData;            // 0x00
    unsigned int nCount;    // 0x08
    unsigned int nStride;   // 0x0C

    bool Empty() const { return pData == nullptr || nCount == 0; }
};

// Sets every entry to zero.
// 0x0000000141024780
void sub_0000000141024780(const Stream_141024780* pStream)
{
    if (pStream->Empty())
        return;
    if (pStream->nStride != 16)
    {
        for (unsigned int i = 0; i < pStream->nCount; ++i)
        {
            *(Quad_141024780*)(pStream->pData + i * pStream->nStride) = Quad_141024780{};
        }
    }
    else
        memset(pStream->pData, 0, pStream->nCount * 16);
}
